#requires -Version 5.1
<#
.SYNOPSIS
  Capture a window (including WebView2 content) to a PNG via PrintWindow.

.DESCRIPTION
  Best-effort window screenshot used by smoke_window.ps1. Uses
  PW_RENDERFULLCONTENT (0x2) so a WebView2/Chromium window renders instead of
  returning a black frame. A screenshot is evidence for the owner/master, not a
  hard gate: smoke_window.ps1 only requires the PNG to exist.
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

# System.Drawing lives in System.Drawing.Common on PowerShell 7 (.NET Core).
Add-Type -AssemblyName System.Drawing.Common -ErrorAction SilentlyContinue
Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Drawing;
using System.Drawing.Imaging;

public static class WindowCapture {
    [DllImport("user32.dll")] static extern bool GetWindowRect(IntPtr hWnd, out RECT rect);
    [DllImport("user32.dll")] static extern bool PrintWindow(IntPtr hWnd, IntPtr hdc, uint flags);
    [StructLayout(LayoutKind.Sequential)] public struct RECT { public int Left, Top, Right, Bottom; }

    public static void Save(IntPtr hWnd, string path) {
        RECT r;
        if (!GetWindowRect(hWnd, out r)) throw new InvalidOperationException("GetWindowRect failed");
        int w = r.Right - r.Left, h = r.Bottom - r.Top;
        if (w <= 0 || h <= 0) throw new InvalidOperationException("window has no size");
        using (var bmp = new Bitmap(w, h)) {
            using (var g = Graphics.FromImage(bmp)) {
                IntPtr hdc = g.GetHdc();
                try { PrintWindow(hWnd, hdc, 0x2); }
                finally { g.ReleaseHdc(hdc); }
            }
            bmp.Save(path, ImageFormat.Png);
        }
    }
}
'@ -ReferencedAssemblies @('System.Drawing.Common', 'System.Drawing.Primitives')

[WindowCapture]::Save([IntPtr]$hwnd, $OutputPath)
Write-Host "screenshot: $OutputPath"
