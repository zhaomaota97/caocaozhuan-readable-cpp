param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [Parameter(Mandatory = $true)]
    [int] $ControlId,
    [int] $WindowMatchControlId = -1,
    [int] $Message = 0x00F5,
    [uint32] $WParam = 0,
    [int] $LParam = 0,
    [string] $DesktopName,
    [int] $TimeoutMilliseconds = 5000,
    [switch] $Post,
    [switch] $Activate,
    [switch] $Worker
)

$ErrorActionPreference = 'Stop'

if ($Worker) {
    Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
public static class DesktopControlSender {
    private const uint SMTO_ABORTIFHUNG = 0x0002;
    private delegate bool EnumWindowProc(IntPtr window, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumWindows(
        EnumWindowProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumChildWindows(
        IntPtr parent, EnumWindowProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);
    [DllImport("user32.dll")]
    private static extern int GetDlgCtrlID(IntPtr window);
    [DllImport("user32.dll")]
    private static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll", CharSet = CharSet.Unicode,
        SetLastError = true)]
    private static extern IntPtr SendMessageTimeout(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam,
        uint flags, uint timeout, out UIntPtr result);
    [DllImport("user32.dll")]
    private static extern bool PostMessage(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam);
    [DllImport("kernel32.dll")]
    private static extern uint GetCurrentThreadId();
    [DllImport("user32.dll")]
    private static extern bool AttachThreadInput(
        uint targetThread, uint currentThread, bool attach);
    [DllImport("user32.dll")]
    private static extern bool BringWindowToTop(IntPtr window);
    [DllImport("user32.dll")]
    private static extern bool SetForegroundWindow(IntPtr window);
    [DllImport("user32.dll")]
    private static extern IntPtr SetActiveWindow(IntPtr window);
    [DllImport("user32.dll")]
    private static extern IntPtr SetFocus(IntPtr window);

    private static void Activate(IntPtr window) {
        uint processId;
        uint targetThread = GetWindowThreadProcessId(window, out processId);
        uint currentThread = GetCurrentThreadId();
        bool attached = targetThread != 0 && targetThread != currentThread &&
            AttachThreadInput(targetThread, currentThread, true);
        try {
            BringWindowToTop(window);
            SetForegroundWindow(window);
            SetActiveWindow(window);
            SetFocus(window);
        } finally {
            if (attached) AttachThreadInput(
                targetThread, currentThread, false);
        }
    }

    public static string Send(
        uint processId, int controlId, int windowMatchControlId, uint message,
        UIntPtr wParam, IntPtr lParam, uint timeout, bool post,
        bool activate) {
        var controls = new List<IntPtr>();
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId) return true;
            if (windowMatchControlId >= 0) {
                if (!IsWindowVisible(window)) return true;
                bool matched = false;
                EnumChildWindows(window, delegate(
                    IntPtr child, IntPtr childParameter) {
                    if (IsWindowVisible(child) &&
                            GetDlgCtrlID(child) == windowMatchControlId) {
                        matched = true;
                        return false;
                    }
                    return true;
                }, IntPtr.Zero);
                if (matched) {
                    controls.Add(window);
                    return false;
                }
                return true;
            }
            if (controlId == 0) {
                controls.Add(window);
                return false;
            }
            EnumChildWindows(window, delegate(
                IntPtr child, IntPtr childParameter) {
                if (GetDlgCtrlID(child) == controlId) controls.Add(child);
                return true;
            }, IntPtr.Zero);
            return true;
        }, IntPtr.Zero);
        if (controls.Count == 0) return "control-not-found";
        if (activate) Activate(controls[0]);
        if (post) {
            return PostMessage(controls[0], message, wParam, lParam)
                ? "sent" : "send-failed";
        }
        UIntPtr sendResult;
        IntPtr sent = SendMessageTimeout(
            controls[0], message, wParam, lParam,
            SMTO_ABORTIFHUNG, timeout, out sendResult);
        if (sent == IntPtr.Zero) return "send-failed";
        return "sent";
    }
}
'@
    $activateRequested = $Activate.IsPresent -or
        $env:CAOCAO_CONTROL_ACTIVATE -eq '1'
    [DesktopControlSender]::Send(
        [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
        [uint32] $Message,
        [UIntPtr] $WParam, [IntPtr] $LParam,
        [uint32] $TimeoutMilliseconds, $Post.IsPresent, $activateRequested)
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
$previousActivate = $env:CAOCAO_CONTROL_ACTIVATE
try {
    if ($Activate) {
        $env:CAOCAO_CONTROL_ACTIVATE = '1'
    } else {
        Remove-Item Env:CAOCAO_CONTROL_ACTIVATE -ErrorAction SilentlyContinue
    }
    & $launcher `
        -Executable $powershell `
        -ArgumentsBase64 '' `
        -WorkingDirectory $PSScriptRoot `
        -DesktopName $DesktopName `
        '-NoProfile' '-ExecutionPolicy' 'Bypass' `
        '-File' $PSCommandPath `
        '-Worker' '-ProcessId' $ProcessId '-ControlId' $ControlId `
        '-WindowMatchControlId' $WindowMatchControlId `
        '-Message' $Message '-WParam' $WParam '-LParam' $LParam `
        $(if ($Post) { '-Post' }) `
        '-TimeoutMilliseconds' $TimeoutMilliseconds
} finally {
    if ($null -eq $previousActivate) {
        Remove-Item Env:CAOCAO_CONTROL_ACTIVATE -ErrorAction SilentlyContinue
    } else {
        $env:CAOCAO_CONTROL_ACTIVATE = $previousActivate
    }
}
