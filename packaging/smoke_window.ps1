#requires -Version 5.1
<#
.SYNOPSIS
  Window-path acceptance gate: launch ThermoGar.exe, wait for the app to be
  HEALTHY, verify the desktop window opened, and capture a screenshot.

.DESCRIPTION
  The real user path is the desktop shell: the Start Menu shortcut starts
  ThermoGar.exe, which shows the app in its own window (not a browser tab and
  not error.html). This script is that path, minus the NSIS install (which
  needs UAC and is covered by smoke_installed.ps1):

    1. start ThermoGar.exe from an unrelated working directory
    2. poll healthcheck.py --json until HEALTHY, measuring seconds
    3. verify the ThermoGar window exists (a real window handle)
    4. verify the window really shows the app: UI Automation text of the
       WebView2 window must contain the app UI (version / sidebar heading)
       and must not contain the error.html text «не запустился»
    5. capture a screenshot of the window for the owner/master

  PASS requires the window to exist and to show the app while HEALTHY. A
  window handle alone is not enough: if the shell gives up and shows
  error.html (the 36-X incident), the healthcheck still
  turns HEALTHY later, but the run fails on the window check: the window shows
  "не запустился" instead of the app, and the screenshot proves it.

.PARAMETER InstallRoot
  Directory containing ThermoGar.exe (an installed copy or a staged payload).
  Defaults to "$env:ProgramFiles\ThermoGar".

.PARAMETER StateRoot
  Optional directory to use as %LOCALAPPDATA% (isolated state, so the user's
  own state is not touched). Launched processes inherit it.

.EXAMPLE
  .\packaging\smoke_window.ps1
  .\packaging\smoke_window.ps1 -InstallRoot .\dist\stage -StateRoot $env:TEMP\tg-win-1
#>
[CmdletBinding()]
param(
    [string]$InstallRoot = "$env:ProgramFiles\ThermoGar",
    [string]$StateRoot,
    [int]$TimeoutSeconds = 1500,
    [string]$ScreenshotPath
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
$ProgressPreference = 'SilentlyContinue'

$InstallRoot = [IO.Path]::GetFullPath($InstallRoot).TrimEnd('\')
$exe = Join-Path $InstallRoot 'ThermoGar.exe'
if (-not (Test-Path -LiteralPath $exe -PathType Leaf)) { throw "SHELL_MISSING: $exe" }

# Default to a writable place: an installed copy lives under Program Files,
# where a non-elevated run cannot write a PNG or the report.
if (-not $ScreenshotPath) { $ScreenshotPath = Join-Path ([IO.Path]::GetTempPath()) 'thermogar-window-screenshot.png' }

function Wait-ForCondition {
    param([scriptblock]$Condition, [int]$Timeout, [double]$Interval = 0.5)
    $deadline = (Get-Date).AddSeconds($Timeout)
    while ((Get-Date) -lt $deadline) {
        if (& $Condition) { return $true }
        Start-Sleep -Seconds $Interval
    }
    return & $Condition
}

function Get-ThermoGarProcesses {
    param([string]$Root)
    $prefix = $Root.TrimEnd('\') + '\'
    return @(Get-Process -Name 'ThermoGar' -ErrorAction SilentlyContinue | Where-Object {
        $path = $null
        try { $path = $_.Path } catch { $path = $null }
        $path -and $path.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase)
    })
}

function Get-ThermoGarWindow {
    param([string]$Root)
    $prefix = $Root.TrimEnd('\') + '\'
    $windows = @(Get-Process -Name 'ThermoGar' -ErrorAction SilentlyContinue | Where-Object {
        try { $_.Path.StartsWith($prefix, [StringComparison]::OrdinalIgnoreCase) } catch { $false }
    } | Where-Object { $_.MainWindowHandle -ne 0 })
    return $windows
}

$results = New-Object System.Collections.Generic.List[object]
$clock = Get-Date
function Add-Result {
    param([int]$Step, [string]$Name, [bool]$Pass, [string]$Detail = '')
    $seconds = [math]::Round(((Get-Date) - $clock).TotalSeconds, 1)
    $clock = Get-Date
    $results.Add([ordered]@{ step = $Step; name = $Name; status = $(if ($Pass) { 'PASS' } else { 'FAIL' }); seconds = $seconds; detail = $Detail })
    Write-Host ("[{0}] step {1}: {2} ({3}s) {4}" -f $(if ($Pass) { 'PASS' } else { 'FAIL' }), $Step, $Name, $seconds, $Detail)
}

$workdir = Join-Path ([IO.Path]::GetTempPath()) ("thermogar-window-" + [Guid]::NewGuid().ToString('N').Substring(0, 8))
New-Item -ItemType Directory -Path $workdir -Force | Out-Null

$previousState = $env:LOCALAPPDATA
if ($StateRoot) {
    if (-not (Test-Path -LiteralPath $StateRoot)) { New-Item -ItemType Directory -Path $StateRoot -Force | Out-Null }
    # Redirect state for the whole script, not just the shell: healthcheck.py
    # and stop.pyw below are launched with & and must read the same run.json the
    # shell's launcher writes.
    $env:LOCALAPPDATA = $StateRoot
}

$healthJson = $null
try {
    # --- 1. start the shell -------------------------------------------------
    $startInfo = New-Object System.Diagnostics.ProcessStartInfo
    $startInfo.FileName = $exe
    $startInfo.Arguments = ''
    $startInfo.WorkingDirectory = $workdir
    $startInfo.UseShellExecute = $false
    $startInfo.CreateNoWindow = $true
    if ($StateRoot) { $startInfo.EnvironmentVariables['LOCALAPPDATA'] = $StateRoot }
    $shellProcess = [System.Diagnostics.Process]::Start($startInfo)
    Start-Sleep -Seconds 2
    $alive = -not $shellProcess.HasExited
    Add-Result 1 'shell started' $alive "pid=$($shellProcess.Id) alive=$alive cwd=$workdir"
    if (-not $alive) { throw "SHELL_EXITED: $($shellProcess.ExitCode)" }

    # --- 2. healthcheck HEALTHY --------------------------------------------
    $python = Join-Path $InstallRoot 'runtime\python.exe'
    $healthScript = Join-Path $InstallRoot 'healthcheck.py'
    $deadline = (Get-Date).AddSeconds($TimeoutSeconds)
    $healthy = $false
    $lastHealth = ''
    while ((Get-Date) -lt $deadline) {
        $raw = & $python $healthScript '--json' 2>&1 | Out-String
        $global:LASTEXITCODE = 0
        $lastHealth = $raw.Trim()
        try {
            $parsed = $lastHealth | ConvertFrom-Json
            if ($parsed.status -eq 'HEALTHY') { $healthJson = $parsed; $healthy = $true; break }
        }
        catch { }
        Start-Sleep -Milliseconds 500
    }
    $elapsedHealth = [math]::Round(($TimeoutSeconds - ($deadline - (Get-Date)).TotalSeconds), 1)
    Add-Result 2 'healthcheck HEALTHY' $healthy "after ${elapsedHealth}s ui_port=$($healthJson.ui_port) last=$lastHealth"

    # --- 3. window exists --------------------------------------------------
    $window = $null
    $found = Wait-ForCondition -Condition {
        $w = @(Get-ThermoGarWindow -Root $InstallRoot)
        if ($w.Count -gt 0) { $script:window = $w[0]; $true } else { $false }
    } -Timeout 60
    if (-not $found -and $healthy) {
        # The shell may have been started before healthcheck; give it a moment.
        $window = @(Get-ThermoGarWindow -Root $InstallRoot) | Select-Object -First 1
        $found = $null -ne $window
    }
    Add-Result 3 'window exists' ([bool]$found) $(if ($found) { "hwnd=$($window.MainWindowHandle) title='$($window.MainWindowTitle)'" } else { 'no ThermoGar window handle' })

    # --- 4. window shows the app (UIA content, gate) -------------------------
    # A window handle alone is not proof: in the 36-X incident the shell showed
    # error.html in a real window and the old check still passed. Read the
    # accessibility tree of the WebView2 window: it must contain the app UI
    # (version / sidebar heading) and must not say «не запустился».
    $uiaOk = $false
    $uiaDetail = 'no window'
    if ($found) {
        try {
            Add-Type -AssemblyName UIAutomationClient
            Add-Type -AssemblyName UIAutomationTypes
            $uiaDeadline = (Get-Date).AddSeconds(90)
            $names = @()
            while ((Get-Date) -lt $uiaDeadline) {
                $names = @()
                try {
                    $element = [System.Windows.Automation.AutomationElement]::FromHandle([IntPtr]$window.MainWindowHandle)
                    $nodes = $element.FindAll([System.Windows.Automation.TreeScope]::Descendants, [System.Windows.Automation.Condition]::TrueCondition)
                    $limit = [Math]::Min($nodes.Count, 800)
                    for ($i = 0; $i -lt $limit; $i++) {
                        $name = $nodes.Item($i).Current.Name
                        if ($name) { $names += [string]$name }
                    }
                } catch { $names = @() }
                $text = $names -join ' | '
                $isError = $text -match 'не запустился'
                $isApp = ($text -match '0\.7\.0') -or ($text -match 'Настройки расчётных разделов')
                if ($isApp -and -not $isError) { $uiaOk = $true; break }
                Start-Sleep -Milliseconds 500
            }
            $sample = (@($names) | Select-Object -First 5) -join ' ; '
            $uiaDetail = "names=$($names.Count) sample=$sample"
        } catch {
            $uiaDetail = "UIA failed: $($_.Exception.Message)"
        }
    }
    Add-Result 4 'window shows app (UIA)' $uiaOk $uiaDetail

    # --- 5. screenshot (best-effort, not a gate) ----------------------------
    # A pixel capture of a WebView2 window is unreliable (PrintWindow may return
    # black), so this step never fails the run: it only records whether a PNG
    # was produced. The real gate is steps 1-4 (shell -> HEALTHY -> window -> app).
    if ($found) {
        try {
            & (Join-Path $PSScriptRoot 'capture_window.ps1') -ProcessId $window.Id -OutputPath $ScreenshotPath
            $captured = Test-Path -LiteralPath $ScreenshotPath
            Add-Result 5 'screenshot (best-effort)' $true $(if ($captured) { $ScreenshotPath } else { 'no PNG produced (WebView2), gate unaffected' })
        }
        catch {
            Add-Result 5 'screenshot (best-effort)' $true "unavailable: $($_.Exception.Message); gate unaffected"
        }
    }
    else {
        Add-Result 5 'screenshot (best-effort)' $true 'skipped: no window'
    }
}
catch {
    Add-Result 0 'exception' $false $_.Exception.Message
}
finally {
    # Stop whatever this run started so the next run starts clean.
    $python = Join-Path $InstallRoot 'runtime\python.exe'
    $stopScript = Join-Path $InstallRoot 'stop.pyw'
    if ((Test-Path -LiteralPath $stopScript) -and (Test-Path -LiteralPath $python)) {
        & $python $stopScript '--json' 2>&1 | Out-Null
        $global:LASTEXITCODE = 0
    }
    foreach ($proc in @(Get-ThermoGarProcesses -Root $InstallRoot)) { try { $proc.Kill() } catch { } }
    Remove-Item -LiteralPath $workdir -Recurse -Force -ErrorAction SilentlyContinue
}

$overall = -not ($results | Where-Object { $_.status -eq 'FAIL' })
$report = [ordered]@{
    schema        = 1
    install_root  = $InstallRoot
    state_root    = $StateRoot
    screenshot    = $ScreenshotPath
    overall       = if ($overall) { 'PASS' } else { 'FAIL' }
    health        = $healthJson
    steps         = $results
}
$reportJson = Join-Path $InstallRoot 'window-smoke.json'
$reportText = $report | ConvertTo-Json -Depth 6
try {
    [IO.File]::WriteAllText($reportJson, $reportText, [Text.UTF8Encoding]::new($false))
}
catch {
    $reportJson = Join-Path ([IO.Path]::GetTempPath()) ("window-smoke-{0}.json" -f [DateTime]::UtcNow.ToString('yyyyMMddTHHmmssZ'))
    [IO.File]::WriteAllText($reportJson, $reportText, [Text.UTF8Encoding]::new($false))
}
Write-Host ''
Write-Host ("OVERALL: {0}" -f $report.overall)
Write-Host "report: $reportJson"

if (-not $overall) { exit 1 }
exit 0
