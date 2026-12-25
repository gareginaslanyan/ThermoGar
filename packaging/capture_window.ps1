#requires -Version 5.1
<#
.SYNOPSIS
  Capture a window (including WebView2 content) to a PNG via PrintWindow.

.DESCRIPTION
  Best-effort window screenshot used by smoke_window.ps1. Uses
  PW_RENDERFULLCONTENT (0x2) so a WebView2/Chromium window renders instead of
  returning a black frame. A screenshot is evidence for the owner/master, not a
  hard gate: smoke_window.ps1 treats this step as non-fatal.

  Notes: System.Drawing on PowerShell 7 is in System.Drawing.Common and, on
  .NET 8+, in System.Private.Windows.GdiPlus — the C# snippet here only declares
  the P/Invoke (System.Runtime.InteropServices), and the bitmap work is done in
  PowerShell so no fragile assembly-reference chain is compiled. WebView2 may
  still produce a black frame; that is acceptable for a best-effort capture.
#>
[CmdletBinding()]
param(
    [int]$ProcessId,
    [string]$OutputPath
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

if (-not $OutputPath) { throw 'OUTPUT_PATH_REQUIRED' }
$proc = Get-Process -Id $ProcessId -ErrorAction Stop
$hwnd = $proc.MainWindowHandle
if ($hwnd -eq 0) { throw "NO_WINDOW_HANDLE for pid $ProcessId" }

Add-Type -AssemblyName System.Drawing.Common -ErrorAction Stop

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;

public static class WindowNative {
    [DllImport("user32.dll")] public static extern bool GetWindowRect(IntPtr hWnd, out RECT rect);
    [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr hWnd, IntPtr hdc, uint flags);
    [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }
}
'@

$rect = New-Object WindowNative+RECT
if (-not [WindowNative]::GetWindowRect([IntPtr]$hwnd, [ref]$rect)) { throw 'GetWindowRect failed' }
$w = $rect.Right - $rect.Left
$h = $rect.Bottom - $rect.Top
if ($w -le 0 -or $h -le 0) { throw 'window has no size' }

$bmp = New-Object System.Drawing.Bitmap ($w), ($h)
$g = [System.Drawing.Graphics]::FromImage($bmp)
$hdc = $g.GetHdc()
try { [WindowNative]::PrintWindow([IntPtr]$hwnd, $hdc, 2) | Out-Null }
finally { $g.ReleaseHdc($hdc) }
$g.Dispose()
$bmp.Save($OutputPath, [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()

Write-Host "screenshot: $OutputPath"
