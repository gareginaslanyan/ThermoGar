$ErrorActionPreference = 'Continue'
Set-Location D:\Pets\ThermoGar-wd30
$env:THERMOGAR_STATE_ROOT = "$env:TEMP\tg30d_state"
$env:PYTHONHASHSEED = '0'
$env:PYTHONUTF8 = '1'
$py = 'D:\Pets\ThermoGar\.venv-windows\Scripts\python.exe'
$appOut = "$env:TEMP\tg30d_app.out.log"
$appErr = "$env:TEMP\tg30d_app.err.log"

$app = Start-Process -FilePath $py `
  -ArgumentList '-m','streamlit','run','app\ThermoGar_app.py','--server.headless','true','--server.port','8642','--server.address','127.0.0.1','--client.toolbarMode','auto' `
  -PassThru -WindowStyle Hidden -RedirectStandardOutput $appOut -RedirectStandardError $appErr
Write-Output ('app pid ' + $app.Id)

$ready = $false
for ($i = 0; $i -lt 120; $i++) {
    Start-Sleep -Seconds 2
    try {
        $c = New-Object Net.Sockets.TcpClient
        $c.Connect('127.0.0.1', 8642)
        $c.Close()
        $ready = $true
        break
    } catch {}
}
Write-Output ('tcp-ready=' + $ready)
if (-not $ready) {
    Write-Output 'APP-STDERR-TAIL:'
    if (Test-Path $appErr) { Get-Content $appErr -Tail 15 }
    Stop-Process -Id $app.Id -Force -ErrorAction SilentlyContinue
    exit 3
}

& $py -B -X utf8 results\wave30_design\scripts\snimki.py --port 8642 2>&1 | Tee-Object -FilePath results\wave30_design\snimki.log
Write-Output ('snimki exit=' + $LASTEXITCODE)

Stop-Process -Id $app.Id -Force -ErrorAction SilentlyContinue
Write-Output 'done'
