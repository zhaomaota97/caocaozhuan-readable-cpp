param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [int] $PollMilliseconds = 25,
    [switch] $Once,
    [switch] $Offscreen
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
    private const uint SWP_NOSIZE = 0x0001;
    private const uint SWP_NOZORDER = 0x0004;
    private const uint SWP_NOACTIVATE = 0x0010;
    private const int OffscreenCoordinate = -32000;
    private delegate bool EnumWindowsProc(IntPtr window, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumWindows(
        EnumWindowsProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll")]
    private static extern bool ShowWindowAsync(IntPtr window, int command);
    [DllImport("user32.dll")]
    private static extern bool SetWindowPos(IntPtr window, IntPtr insertAfter,
        int x, int y, int width, int height, uint flags);
    [DllImport("user32.dll")]
    private static extern bool GetWindowRect(IntPtr window, out Rect rect);
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);
    [StructLayout(LayoutKind.Sequential)]
    private struct Rect { public int Left, Top, Right, Bottom; }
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
    public static int MoveAllOffscreen(uint processId) {
        int moved = 0;
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId || !IsWindowVisible(window)) return true;
            Rect rect;
            if (GetWindowRect(window, out rect) &&
                    rect.Left <= OffscreenCoordinate + 1024) return true;
            if (SetWindowPos(window, IntPtr.Zero,
                    OffscreenCoordinate, OffscreenCoordinate, 0, 0,
                    SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE)) {
                ++moved;
            }
            return true;
        }, IntPtr.Zero);
        return moved;
    }
}
'@

$reported = $false
do {
    if (-not (Get-Process -Id $ProcessId -ErrorAction SilentlyContinue)) {
        exit 0
    }
    $affected = if ($Offscreen) {
        [ProcessWindowHider]::MoveAllOffscreen([uint32] $ProcessId)
    } else {
        [ProcessWindowHider]::HideAll([uint32] $ProcessId)
    }
    if ($affected -gt 0 -and -not $reported) {
        $action = if ($Offscreen) { 'Moved offscreen' } else { 'Hid' }
        Write-Output "$action $affected window(s) for process $ProcessId."
        $reported = $true
    }
    if ($Once) { exit 0 }
    Start-Sleep -Milliseconds $PollMilliseconds
} while ($true)
