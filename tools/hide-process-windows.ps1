param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [int] $PollMilliseconds = 25,
    [switch] $Once
)

$ErrorActionPreference = 'Stop'
if ($PollMilliseconds -lt 10) {
    throw 'PollMilliseconds must be at least 10.'
}

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
public static class ProcessWindowHider {
    private const int SW_HIDE = 0;
    private delegate bool EnumWindowsProc(IntPtr window, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumWindows(
        EnumWindowsProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll")]
    private static extern bool ShowWindowAsync(IntPtr window, int command);
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);
    public static int HideAll(uint processId) {
        int hidden = 0;
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner == processId && IsWindowVisible(window) &&
                    ShowWindowAsync(window, SW_HIDE)) {
                ++hidden;
            }
            return true;
        }, IntPtr.Zero);
        return hidden;
    }
}
'@

$reported = $false
do {
    if (-not (Get-Process -Id $ProcessId -ErrorAction SilentlyContinue)) {
        exit 0
    }
    $hidden = [ProcessWindowHider]::HideAll([uint32] $ProcessId)
    if ($hidden -gt 0 -and -not $reported) {
        Write-Output "Hid $hidden window(s) for process $ProcessId."
        $reported = $true
    }
    if ($Once) { exit 0 }
    Start-Sleep -Milliseconds $PollMilliseconds
} while ($true)
