param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [Parameter(Mandatory = $true)]
    [ValidateSet('Click', 'RightClick', 'DoubleClick', 'Key')]
    [string] $Action,
    [string] $DesktopName,
    [int] $X = 320,
    [int] $Y = 220,
    [int] $Key = 0x0D,
    [switch] $Worker
)

$ErrorActionPreference = 'Stop'

if ($Worker) {
    Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;

public static class HiddenDesktopInput {
    private const uint MOUSEEVENTF_LEFTDOWN = 0x0002;
    private const uint MOUSEEVENTF_LEFTUP = 0x0004;
    private const uint MOUSEEVENTF_RIGHTDOWN = 0x0008;
    private const uint MOUSEEVENTF_RIGHTUP = 0x0010;
    private const uint KEYEVENTF_KEYUP = 0x0002;

    [DllImport("user32.dll")]
    private static extern bool SetCursorPos(int x, int y);
    [DllImport("user32.dll")]
    private static extern void mouse_event(
        uint flags, uint dx, uint dy, uint data, UIntPtr extraInfo);
    [DllImport("user32.dll")]
    private static extern void keybd_event(
        byte virtualKey, byte scanCode, uint flags, UIntPtr extraInfo);

    public static bool Click(int x, int y) {
        if (!SetCursorPos(x, y)) return false;
        mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, UIntPtr.Zero);
        mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, UIntPtr.Zero);
        return true;
    }

    public static bool DoubleClick(int x, int y) {
        if (!Click(x, y)) return false;
        System.Threading.Thread.Sleep(100);
        if (!SetCursorPos(x, y)) return false;
        mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, UIntPtr.Zero);
        mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, UIntPtr.Zero);
        return true;
    }

    public static bool RightClick(int x, int y) {
        if (!SetCursorPos(x, y)) return false;
        mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, UIntPtr.Zero);
        mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, UIntPtr.Zero);
        return true;
    }

    public static bool PressKey(byte key) {
        keybd_event(key, 0, 0, UIntPtr.Zero);
        keybd_event(key, 0, KEYEVENTF_KEYUP, UIntPtr.Zero);
        return true;
    }
}
'@
    if ($Action -eq 'Click') {
        $sent = [HiddenDesktopInput]::Click($X, $Y)
    } elseif ($Action -eq 'RightClick') {
        $sent = [HiddenDesktopInput]::RightClick($X, $Y)
    } elseif ($Action -eq 'DoubleClick') {
        $sent = [HiddenDesktopInput]::DoubleClick($X, $Y)
    } else {
        $sent = [HiddenDesktopInput]::PressKey([byte] $Key)
    }
    if ($sent) { Write-Output 'sent' } else { Write-Output 'send-failed' }
    exit 0
}

if ([string]::IsNullOrEmpty($DesktopName)) {
    throw 'DesktopName is required'
}
if (-not (Get-Process -Id $ProcessId -ErrorAction SilentlyContinue)) {
    throw 'target process is not running'
}

$launcher = Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'
$powershell = Join-Path $PSHOME 'powershell.exe'
& $launcher `
    -Executable $powershell `
    -ArgumentsBase64 '' `
    -WorkingDirectory $PSScriptRoot `
    -DesktopName $DesktopName `
    '-NoProfile' '-ExecutionPolicy' 'Bypass' `
    '-File' $PSCommandPath `
    '-Worker' '-ProcessId' $ProcessId '-Action' $Action `
    '-X' $X '-Y' $Y '-Key' $Key
