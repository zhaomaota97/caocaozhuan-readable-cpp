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
    [DllImport("user32.dll", CharSet = CharSet.Unicode,
        SetLastError = true)]
    private static extern IntPtr SendMessageTimeout(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam,
        uint flags, uint timeout, out UIntPtr result);
    [DllImport("user32.dll")]
    private static extern bool PostMessage(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam);

    public static string Send(
        uint processId, int controlId, int windowMatchControlId, uint message,
        UIntPtr wParam, IntPtr lParam, uint timeout, bool post) {
        var controls = new List<IntPtr>();
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId) return true;
            if (windowMatchControlId >= 0) {
                bool matched = false;
                EnumChildWindows(window, delegate(
                    IntPtr child, IntPtr childParameter) {
                    if (GetDlgCtrlID(child) == windowMatchControlId) {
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
    [DesktopControlSender]::Send(
        [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
        [uint32] $Message,
        [UIntPtr] $WParam, [IntPtr] $LParam,
        [uint32] $TimeoutMilliseconds, $Post.IsPresent)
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
    '-Worker' '-ProcessId' $ProcessId '-ControlId' $ControlId `
    '-WindowMatchControlId' $WindowMatchControlId `
    '-Message' $Message '-WParam' $WParam '-LParam' $LParam `
    $(if ($Post) { '-Post' }) `
    '-TimeoutMilliseconds' $TimeoutMilliseconds
