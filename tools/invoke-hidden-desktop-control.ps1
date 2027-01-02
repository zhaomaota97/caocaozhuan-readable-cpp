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
    [switch] $Focus,
    [switch] $GetActive,
    [switch] $MoveCursor,
    [switch] $LeftClick,
    [switch] $MoveBeforeClick,
    [switch] $PostMoveBeforeClick,
    [ValidateRange(0, 2000)]
    [int] $MoveBeforeClickDelayMilliseconds = 0,
    [switch] $PhysicalClick,
    [switch] $MapScroll,
    [int] $ScrollInterruptLParam = 0,
    [ValidateRange(50, 2000)]
    [int] $ScrollInterruptDelayMilliseconds = 1200,
    [switch] $DoubleClick,
    [switch] $PrintResult,
    [switch] $AllowMissing,
    [string] $ResultFile,
    [switch] $Embedded,
    [switch] $Worker
)

$ErrorActionPreference = 'Stop'

if ($Worker) {
    if (-not ('DesktopControlSender' -as [type])) {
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

    [DllImport("user32.dll")]
    private static extern IntPtr GetActiveWindow();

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

    [DllImport("user32.dll")]
    private static extern void mouse_event(
        uint flags, uint dx, uint dy, uint data, UIntPtr extraInfo);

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

    private static void Focus(IntPtr window) {
        uint processId;
        uint targetThread = GetWindowThreadProcessId(window, out processId);
        uint currentThread = GetCurrentThreadId();
        bool attached = targetThread != 0 && targetThread != currentThread &&
            AttachThreadInput(targetThread, currentThread, true);
        try {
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
        bool activate, bool focus, bool moveCursor, bool printResult) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return "control-not-found";
        if (activate) Activate(controls[0]);
        if (focus) Focus(controls[0]);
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
        bool moveCursor, bool moveBeforeClick, bool postMoveBeforeClick,
        uint moveBeforeClickDelayMilliseconds,
        uint clickHoldMilliseconds) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return "control-not-found";
        var window = controls[0];
        if (activate) Activate(window);
        if (moveCursor) PositionCursor(window, lParam);
        if (moveCursor) RecordCursor(window, lParam, true);
        if (moveBeforeClick) {
            if (postMoveBeforeClick) {
                if (!PostMessage(window, 0x0200U, UIntPtr.Zero, lParam))
                    return "send-failed";
            } else {
                UIntPtr moveResult;
                IntPtr moved = SendMessageTimeout(
                    window, 0x0200U, UIntPtr.Zero, lParam,
                    SMTO_ABORTIFHUNG, timeout, out moveResult);
                if (moved == IntPtr.Zero) return "send-failed";
            }
            if (moveBeforeClickDelayMilliseconds > 0) {
                System.Threading.Thread.Sleep(
                    (int) moveBeforeClickDelayMilliseconds);
            }
        }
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

    public static string MapScroll(
            uint processId, int controlId, int windowMatchControlId,
            ulong windowHandle, IntPtr edgeLParam, IntPtr interruptLParam,
            uint timeout, uint interruptDelayMilliseconds) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return new string(new[] {
            'c','o','n','t','r','o','l','-','n','o','t','-','f','o','u','n','d' });
        var window = controls[0];
        Activate(window);
        PositionCursor(window, edgeLParam);
        RecordCursor(window, edgeLParam, true);

        var interrupt = new System.Threading.Thread(delegate() {
            System.Threading.Thread.Sleep((int) interruptDelayMilliseconds);
            PositionCursor(window, interruptLParam);
            PostMessage(
                window, 0x0204U, new UIntPtr(2), interruptLParam);
            System.Threading.Thread.Sleep(20);
            PostMessage(
                window, 0x0205U, UIntPtr.Zero, interruptLParam);
        });
        interrupt.IsBackground = true;
        interrupt.Start();

        UIntPtr moveResult;
        IntPtr moved = SendMessageTimeout(
            window, 0x0200U, UIntPtr.Zero, edgeLParam,
            SMTO_ABORTIFHUNG, timeout, out moveResult);
        interrupt.Join((int) timeout + 1000);
        return moved == IntPtr.Zero
            ? new string(new[] {'s','e','n','d','-','f','a','i','l','e','d'})
            : new string(new[] {'s','e','n','t'});
    }

    public static string PhysicalClick(
        uint processId, int controlId, int windowMatchControlId,
        ulong windowHandle, IntPtr lParam, uint timeout,
        bool doubleClick) {
        var controls = FindControls(
            processId, controlId, windowMatchControlId, windowHandle);
        if (controls.Count == 0) return "control-not-found";
        var window = controls[0];
        Activate(window);
        var packed = lParam.ToInt64();
        var point = new Point {
            X = (short) (packed & 0xffff),
            Y = (short) ((packed >> 16) & 0xffff),
        };
        if (!ClientToScreen(window, ref point)) return "screen-map-failed";
        if (!SetCursorPos(point.X, point.Y)) return "cursor-move-failed";
        System.Threading.Thread.Sleep(60);
        mouse_event(0x0002U, 0, 0, 0, UIntPtr.Zero);
        System.Threading.Thread.Sleep(45);
        mouse_event(0x0004U, 0, 0, 0, UIntPtr.Zero);
        if (doubleClick) {
            System.Threading.Thread.Sleep(80);
            mouse_event(0x0002U, 0, 0, 0, UIntPtr.Zero);
            System.Threading.Thread.Sleep(45);
            mouse_event(0x0004U, 0, 0, 0, UIntPtr.Zero);
        }
        return doubleClick ? "double-clicked" : "clicked";
    }

    public static string ActiveWindow(
        uint processId, int controlId, bool activate) {
        var controls = FindControls(processId, controlId, -1, 0);
        if (controls.Count == 0) return "control-not-found";
        var window = controls[0];
        var root = GetAncestor(window, 2);
        if (activate) Activate(window);
        uint process;
        uint targetThread = GetWindowThreadProcessId(root, out process);
        uint currentThread = GetCurrentThreadId();
        bool attached = targetThread != 0 && targetThread != currentThread &&
            AttachThreadInput(targetThread, currentThread, true);
        try {
            return String.Format(
                "active={0:X} root={1:X}",
                GetActiveWindow().ToInt64(), root.ToInt64());
        } finally {
            if (attached) AttachThreadInput(
                targetThread, currentThread, false);
        }
    }

    private static List<IntPtr> FindControls(
        uint processId, int controlId, int windowMatchControlId,
        ulong windowHandle) {
        var controls = new List<IntPtr>();
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId) return true;
            if (windowHandle != 0) {
                IntPtr exact = IntPtr.Zero;
                if (unchecked((ulong) window.ToInt64()) == windowHandle) {
                    exact = window;
                } else {
                    EnumChildWindows(window, delegate(IntPtr child, IntPtr unused) {
                        if (unchecked((ulong) child.ToInt64()) == windowHandle) {
                            exact = child;
                            return false;
                        }
                        return true;
                    }, IntPtr.Zero);
                }
                if (exact == IntPtr.Zero) return true;
                if (controlId == 0) {
                    controls.Add(exact);
                } else {
                    EnumChildWindows(exact, delegate(
                        IntPtr child, IntPtr unused) {
                        if (IsWindowVisible(child) &&
                                GetDlgCtrlID(child) == controlId) {
                            controls.Add(child);
                            return false;
                        }
                        return true;
                    }, IntPtr.Zero);
                }
                return false;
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
    }
    $activateRequested = $Activate.IsPresent -or
        $env:CAOCAO_CONTROL_ACTIVATE -eq '1'
    if ($GetActive) {
        $workerResult = [DesktopControlSender]::ActiveWindow(
            [uint32] $ProcessId, $ControlId, $activateRequested)
    } elseif ($MapScroll) {
        $workerResult = [DesktopControlSender]::MapScroll(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            $WindowHandle, [IntPtr] $LParam, [IntPtr] $ScrollInterruptLParam,
            [uint32] $TimeoutMilliseconds,
            [uint32] $ScrollInterruptDelayMilliseconds)
    } elseif ($PhysicalClick) {
        $workerResult = [DesktopControlSender]::PhysicalClick(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            $WindowHandle, [IntPtr] $LParam,
            [uint32] $TimeoutMilliseconds, $DoubleClick.IsPresent)
    } elseif ($LeftClick) {
        $workerResult = [DesktopControlSender]::Click(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            $WindowHandle,
            [IntPtr] $LParam, [uint32] $TimeoutMilliseconds,
            $Post.IsPresent, $activateRequested, $MoveCursor.IsPresent,
            $MoveBeforeClick.IsPresent,
            $PostMoveBeforeClick.IsPresent,
            [uint32] $MoveBeforeClickDelayMilliseconds,
            [uint32] $ClickHoldMilliseconds)
    } else {
        $workerResult = [DesktopControlSender]::Send(
            [uint32] $ProcessId, $ControlId, $WindowMatchControlId,
            [uint32] $Message,
            $WindowHandle,
            [UIntPtr] $WParam, [IntPtr] $LParam,
            [uint32] $TimeoutMilliseconds, $Post.IsPresent, $activateRequested,
            $Focus.IsPresent,
            $MoveCursor.IsPresent, $PrintResult.IsPresent)
    }
    if (-not [string]::IsNullOrEmpty($ResultFile)) {
        [System.IO.File]::WriteAllText(
            $ResultFile, $workerResult,
            [System.Text.UTF8Encoding]::new($false))
    }
    if ($Embedded) {
        return $workerResult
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

$persistentPipeName = $env:CAOCAO_CONTROL_PIPE
if (-not [string]::IsNullOrWhiteSpace($persistentPipeName)) {
    if (-not [string]::IsNullOrEmpty($ResultFile)) {
        Remove-Item -LiteralPath $ResultFile -Force -ErrorAction SilentlyContinue
    }
    $request = [ordered] @{
        ProcessId = $ProcessId
        ControlId = $ControlId
        WindowMatchControlId = $WindowMatchControlId
        WindowHandle = $WindowHandle
        Message = $Message
        WParam = $WParam
        LParam = $LParam
        TimeoutMilliseconds = $TimeoutMilliseconds
        ClickHoldMilliseconds = $ClickHoldMilliseconds
        MoveBeforeClickDelayMilliseconds =
            $MoveBeforeClickDelayMilliseconds
        Post = $Post.IsPresent
        Activate = ($Activate.IsPresent -or
            $env:CAOCAO_CONTROL_ACTIVATE -eq '1')
        Focus = $Focus.IsPresent
        GetActive = $GetActive.IsPresent
        MoveCursor = $MoveCursor.IsPresent
        LeftClick = $LeftClick.IsPresent
        MoveBeforeClick = $MoveBeforeClick.IsPresent
        PostMoveBeforeClick = $PostMoveBeforeClick.IsPresent
        PhysicalClick = $PhysicalClick.IsPresent
        MapScroll = $MapScroll.IsPresent
        ScrollInterruptLParam = $ScrollInterruptLParam
        ScrollInterruptDelayMilliseconds = $ScrollInterruptDelayMilliseconds
        DoubleClick = $DoubleClick.IsPresent
        PrintResult = $PrintResult.IsPresent
        AllowMissing = $AllowMissing.IsPresent
        ResultFile = $ResultFile
    }
    $client = [IO.Pipes.NamedPipeClientStream]::new(
        '.', $persistentPipeName,
        [IO.Pipes.PipeDirection]::InOut,
        [IO.Pipes.PipeOptions]::None)
    try {
        $client.Connect($TimeoutMilliseconds)
        $writer = [IO.StreamWriter]::new(
            $client, [Text.UTF8Encoding]::new($false), 4096, $true)
        $reader = [IO.StreamReader]::new(
            $client, [Text.UTF8Encoding]::new($false), $false, 4096, $true)
        try {
            $writer.WriteLine(($request | ConvertTo-Json -Compress))
            $writer.Flush()
            $responseLine = $reader.ReadLine()
        } finally {
            $reader.Dispose()
            $writer.Dispose()
        }
    } finally {
        $client.Dispose()
    }
    if ([string]::IsNullOrWhiteSpace($responseLine)) {
        throw 'persistent hidden-desktop control returned no response'
    }
    $response = $responseLine | ConvertFrom-Json
    $controlHostProcessId = $env:CAOCAO_CONTROL_HOST_PID
    if (-not [string]::IsNullOrWhiteSpace($controlHostProcessId)) {
        Write-Output $controlHostProcessId
    }
    if (-not [string]::IsNullOrEmpty([string] $response.workerResult) -and
            [string] $response.workerResult -ne 'sent') {
        Write-Output ([string] $response.workerResult)
    }
    if (-not [string]::IsNullOrEmpty($ResultFile) -and
            (Test-Path -LiteralPath $ResultFile)) {
        Write-Output (Get-Content -LiteralPath $ResultFile -Raw)
    }
    Write-Output 'sent'
    if ($response.failed -and -not (
            $AllowMissing -and $response.workerResult -eq 'control-not-found')) {
        exit 1
    }
    exit 0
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
        '-ClickHoldMilliseconds', $ClickHoldMilliseconds,
        '-ScrollInterruptLParam', $ScrollInterruptLParam,
        '-ScrollInterruptDelayMilliseconds',
            $ScrollInterruptDelayMilliseconds
    )
    if (-not [string]::IsNullOrEmpty($ResultFile)) {
        $workerArguments += @('-ResultFile', $ResultFile)
    }
    if ($Post) { $workerArguments += '-Post' }
    if ($Focus) { $workerArguments += '-Focus' }
    if ($GetActive) { $workerArguments += '-GetActive' }
    if ($MoveCursor) { $workerArguments += '-MoveCursor' }
    if ($LeftClick) { $workerArguments += '-LeftClick' }
    if ($MoveBeforeClick) { $workerArguments += '-MoveBeforeClick' }
    if ($PostMoveBeforeClick) { $workerArguments += '-PostMoveBeforeClick' }
    if ($MoveBeforeClickDelayMilliseconds -gt 0) {
        $workerArguments += @(
            '-MoveBeforeClickDelayMilliseconds',
            $MoveBeforeClickDelayMilliseconds)
    }
    if ($PhysicalClick) { $workerArguments += '-PhysicalClick' }
    if ($MapScroll) { $workerArguments += '-MapScroll' }
    if ($DoubleClick) { $workerArguments += '-DoubleClick' }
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
