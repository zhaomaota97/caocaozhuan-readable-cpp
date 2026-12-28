param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [Parameter(Mandatory = $true)]
    [int] $ControlId,
    [int] $WindowMatchControlId = -1,
    [UInt64] $WindowHandle = 0,
    [int] $Message = 0x00F5,
    [uint32] $WParam = 0,
    [int] $LParam = 0,
    [string] $DesktopName,
    [int] $TimeoutMilliseconds = 5000,
    [ValidateRange(50, 2000)]
    [int] $ClickHoldMilliseconds = 150,
    [switch] $Post,
    [switch] $Activate,
    [switch] $MoveCursor,
    [switch] $LeftClick,
    [switch] $PrintResult,
    [switch] $AllowMissing,
    [string] $ResultFile,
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
    [DllImport("user32.dll")]
    private static extern IntPtr GetAncestor(IntPtr window, uint flags);

    [StructLayout(LayoutKind.Sequential)]
    private struct Point {
        public int X;
        public int Y;
    }

    [DllImport("user32.dll")]
    private static extern bool ClientToScreen(
        IntPtr window, ref Point point);

    [DllImport("user32.dll")]
    private static extern bool SetCursorPos(int x, int y);

    private static void Activate(IntPtr window) {
        var root = GetAncestor(window, 2);
        if (root != IntPtr.Zero) window = root;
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

    private static void PositionCursor(IntPtr window, IntPtr lParam) {
        var packed = lParam.ToInt64();
        var point = new Point {
            X = (short) (packed & 0xffff),
            Y = (short) ((packed >> 16) & 0xffff),
        };
        if (!ClientToScreen(window, ref point)) return;
        SetCursorPos(point.X, point.Y);
    }

    private static void RecordCursor(
            IntPtr window, IntPtr lParam, bool enabled) {
        UIntPtr result;
        SendMessageTimeout(
            window, enabled ? 0x804AU : 0x804BU, UIntPtr.Zero,
            enabled ? lParam : IntPtr.Zero, SMTO_ABORTIFHUNG,
            1000, out result);
    }

    public static string Send(
        uint processId, int controlId, int windowMatchControlId, uint message,
        ulong windowHandle,
        UIntPtr wParam, IntPtr lParam, uint timeout, bool post,
        bool activate, bool moveCursor, bool printResult) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return "control-not-found";
        if (activate) Activate(controls[0]);
        if (moveCursor) {
            PositionCursor(controls[0], lParam);
            System.Threading.Thread.Sleep(20);
        }
        // A synthetic coordinate must remain authoritative until another
        // synthetic command replaces it. Clearing it on unrelated controls
        // makes the next map frame fall back to the hidden desktop's physical
        // pointer and can turn a destination click into a same-cell click.
        if (moveCursor) RecordCursor(controls[0], lParam, true);
        if (post) {
            return PostMessage(controls[0], message, wParam, lParam)
                ? "sent" : "send-failed";
        }
        UIntPtr sendResult;
        IntPtr sent = SendMessageTimeout(
            controls[0], message, wParam, lParam,
            SMTO_ABORTIFHUNG, timeout, out sendResult);
        if (sent == IntPtr.Zero) return "send-failed";
        return printResult ? sendResult.ToUInt32().ToString() : "sent";
    }

    public static string Click(
        uint processId, int controlId, int windowMatchControlId,
        ulong windowHandle,
        IntPtr lParam, uint timeout, bool post, bool activate,
        bool moveCursor, uint clickHoldMilliseconds) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return "control-not-found";
        var window = controls[0];
        if (activate) Activate(window);
        if (moveCursor) PositionCursor(window, lParam);
        if (moveCursor) RecordCursor(window, lParam, true);
        System.Threading.Thread.Sleep(20);
        if (post) {
            if (!PostMessage(window, 0x0201U, new UIntPtr(1), lParam))
                return String.Empty;
            System.Threading.Thread.Sleep((int) clickHoldMilliseconds);
            return PostMessage(window, 0x0202U, UIntPtr.Zero, lParam)
                ? new string(new[] {'s', 'e', 'n', 't'}) : String.Empty;
        }
        UIntPtr sendResult;
        IntPtr sent = SendMessageTimeout(
            window, 0x0201U, new UIntPtr(1), lParam,
            SMTO_ABORTIFHUNG, timeout, out sendResult);
        if (sent == IntPtr.Zero) return "send-failed";
        System.Threading.Thread.Sleep((int) clickHoldMilliseconds);
        sent = SendMessageTimeout(
            window, 0x0202U, UIntPtr.Zero, lParam,
            SMTO_ABORTIFHUNG, timeout, out sendResult);
        return sent == IntPtr.Zero ? "send-failed" : "sent";
    }

    private static List<IntPtr> FindControls(
        uint processId, int controlId, int windowMatchControlId,
        ulong windowHandle) {
        var controls = new List<IntPtr>();
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId) return true;
            if (windowHandle != 0 &&
                    unchecked((ulong) window.ToInt64()) != windowHandle) {
                return true;
            }
            if (windowMatchControlId >= 0) {
                if (!IsWindowVisible(window)) return true;
                EnumChildWindows(window, delegate(
                    IntPtr child, IntPtr childParameter) {
                    // The anchor control can be temporarily hidden by the
                    // native status-UI toggle while its owning top-level
                    // window still receives map input. Keep the stable
                    // control identity as the owner discriminator instead
                    // of requiring the anchor itself to stay visible.
                    if (GetDlgCtrlID(child) == windowMatchControlId) {
                        if (controlId == 0) {
                            if (!controls.Contains(window)) controls.Add(window);
                            return true;
                        }
                        EnumChildWindows(window, delegate(
                            IntPtr target, IntPtr targetParameter) {
                            if (IsWindowVisible(target) &&
                                    GetDlgCtrlID(target) == controlId) {
                                controls.Add(target);
                                return false;
                            }
                            return true;
                        }, IntPtr.Zero);
                        return false;
                    }
                    return true;
                }, IntPtr.Zero);
                return controlId == 0 || controls.Count == 0;
            }
            if (controlId == 0) {
                controls.Add(window);
                return false;
            }
            EnumChildWindows(window, delegate(
                IntPtr child, IntPtr childParameter) {
                if (IsWindowVisible(child) &&
                        GetDlgCtrlID(child) == controlId) {
                    controls.Add(child);
                    return false;
                }
                return true;
            }, IntPtr.Zero);
            return controls.Count == 0;
        }, IntPtr.Zero);
        if (windowMatchControlId >= 0 && controlId == 0 &&
                controls.Count > 1) {
            // EnumWindows walks top-level windows in z-order. Modal popups
            // can retain the same stable anchor id as the main window while
            // the map still owns synthetic input. The bottom-most matching
            // top-level window is the main game window in this process.
            return new List<IntPtr> { controls[controls.Count - 1] };
        }
        return controls;
    }
}
'@
    $activateRequested = $Activate.IsPresent -or
        $env:CAOCAO_CONTROL_ACTIVATE -eq '1'
    if ($LeftClick) {
        $workerResult = [DesktopControlSender]::Click(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            $WindowHandle,
            [IntPtr] $LParam, [uint32] $TimeoutMilliseconds,
            $Post.IsPresent, $activateRequested, $MoveCursor.IsPresent,
            [uint32] $ClickHoldMilliseconds)
    } else {
        $workerResult = [DesktopControlSender]::Send(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            [uint32] $Message,
            $WindowHandle,
            [UIntPtr] $WParam, [IntPtr] $LParam,
            [uint32] $TimeoutMilliseconds, $Post.IsPresent, $activateRequested,
            $MoveCursor.IsPresent, $PrintResult.IsPresent)
    }
    if (-not [string]::IsNullOrEmpty($ResultFile)) {
        [System.IO.File]::WriteAllText(
            $ResultFile, $workerResult,
            [System.Text.UTF8Encoding]::new($false))
    }
    Write-Output $workerResult
    $failed = $workerResult -match 'control-not-found|send-failed|process-open-failed|allocation-failed|write-failed|read-failed'
    if ($failed -and
            -not ($AllowMissing -and $workerResult -eq 'control-not-found')) {
        exit 1
    }
    exit 0
}

if ([string]::IsNullOrEmpty($DesktopName)) {
    throw 'DesktopName is required'
}
if (-not (Get-Process -Id $ProcessId -ErrorAction SilentlyContinue)) {
    throw 'target process is not running'
}
if (-not [string]::IsNullOrEmpty($ResultFile)) {
    Remove-Item -LiteralPath $ResultFile -Force -ErrorAction SilentlyContinue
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
    $workerArguments = @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', $PSCommandPath,
        '-Worker', '-ProcessId', $ProcessId, '-ControlId', $ControlId,
        '-WindowMatchControlId', $WindowMatchControlId,
        '-WindowHandle', $WindowHandle,
        '-Message', $Message, '-WParam', $WParam, '-LParam', $LParam,
        '-TimeoutMilliseconds', $TimeoutMilliseconds,
        '-ClickHoldMilliseconds', $ClickHoldMilliseconds
    )
    if (-not [string]::IsNullOrEmpty($ResultFile)) {
        $workerArguments += @('-ResultFile', $ResultFile)
    }
    if ($Post) { $workerArguments += '-Post' }
    if ($MoveCursor) { $workerArguments += '-MoveCursor' }
    if ($LeftClick) { $workerArguments += '-LeftClick' }
    if ($PrintResult) { $workerArguments += '-PrintResult' }
    if ($AllowMissing) { $workerArguments += '-AllowMissing' }
    & $launcher `
        -Executable $powershell `
        -ArgumentsBase64 '' `
        -WorkingDirectory $PSScriptRoot `
        -DesktopName $DesktopName `
        @workerArguments
    if ($LASTEXITCODE -ne 0) {
        throw "hidden desktop control failed with exit code $LASTEXITCODE"
    }
    if (-not [string]::IsNullOrEmpty($ResultFile) -and
            (Test-Path -LiteralPath $ResultFile)) {
        Write-Output (Get-Content -LiteralPath $ResultFile -Raw)
    }
    Write-Output 'sent'
} finally {
    if ($null -eq $previousActivate) {
        Remove-Item Env:CAOCAO_CONTROL_ACTIVATE -ErrorAction SilentlyContinue
    } else {
        $env:CAOCAO_CONTROL_ACTIVATE = $previousActivate
    }
}
