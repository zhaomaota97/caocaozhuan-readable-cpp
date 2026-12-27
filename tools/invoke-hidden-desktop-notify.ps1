param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [Parameter(Mandatory = $true)]
    [int] $ListControlId,
    [int] $NotificationCode = -108,
    [int] $Item = 0,
    [int] $SubItem = 0,
    [string] $DesktopName,
    [int] $TimeoutMilliseconds = 5000,
    [switch] $SetSelectedItem,
    [switch] $Post,
    [switch] $GetItemRect,
    [switch] $PrintResult,
    [switch] $Worker
)

$ErrorActionPreference = 'Stop'

if ($Worker) {
    Add-Type -TypeDefinition @"
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;

public static class HiddenDesktopNotify {
    private const uint PROCESS_VM_OPERATION = 0x0008;
    private const uint PROCESS_VM_READ = 0x0010;
    private const uint PROCESS_VM_WRITE = 0x0020;
    private const uint MEM_COMMIT = 0x1000;
    private const uint MEM_RESERVE = 0x2000;
    private const uint MEM_RELEASE = 0x8000;
    private const uint PAGE_READWRITE = 0x04;
    private const uint SMTO_ABORTIFHUNG = 0x0002;

    private delegate bool EnumWindowProc(IntPtr window, IntPtr parameter);

    [DllImport("user32.dll")]
    private static extern bool EnumWindows(
        EnumWindowProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumChildWindows(
        IntPtr parent, EnumWindowProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool IsWindowVisible(IntPtr window);
    [DllImport("user32.dll")]
    private static extern int GetDlgCtrlID(IntPtr window);
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);
    [DllImport("user32.dll")]
    private static extern IntPtr GetParent(IntPtr window);
    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr SendMessageTimeout(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam,
        uint flags, uint timeout, out UIntPtr result);
    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool PostMessage(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern IntPtr OpenProcess(
        uint access, bool inheritHandle, uint processId);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern IntPtr VirtualAllocEx(
        IntPtr process, IntPtr address, UIntPtr size, uint allocationType,
        uint protect);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool VirtualFreeEx(
        IntPtr process, IntPtr address, UIntPtr size, uint freeType);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool WriteProcessMemory(
        IntPtr process, IntPtr address, byte[] buffer, UIntPtr size,
        out UIntPtr written);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool ReadProcessMemory(
        IntPtr process, IntPtr address, byte[] buffer, UIntPtr size,
        out UIntPtr read);
    [DllImport("kernel32.dll")]
    private static extern bool CloseHandle(IntPtr handle);

    private static IntPtr FindList(uint processId, int controlId) {
        IntPtr found = IntPtr.Zero;
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId || !IsWindowVisible(window)) return true;
            EnumChildWindows(window, delegate(IntPtr child, IntPtr childParameter) {
                if (IsWindowVisible(child) && GetDlgCtrlID(child) == controlId) {
                    found = child;
                    return false;
                }
                return true;
            }, IntPtr.Zero);
            return found == IntPtr.Zero;
        }, IntPtr.Zero);
        return found;
    }

    public static string Send(
            uint processId, int controlId, int code, int item, int subItem,
            uint timeout, bool post, bool printResult) {
        IntPtr list = FindList(processId, controlId);
        if (list == IntPtr.Zero) return "control-not-found";
        IntPtr parent = GetParent(list);
        if (parent == IntPtr.Zero) return "parent-not-found";

        IntPtr process = OpenProcess(
            PROCESS_VM_OPERATION | PROCESS_VM_READ | PROCESS_VM_WRITE,
            false, processId);
        if (process == IntPtr.Zero) return "process-open-failed";
        IntPtr remote = IntPtr.Zero;
        try {
            remote = VirtualAllocEx(
                process, IntPtr.Zero, new UIntPtr(0x14),
                MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (remote == IntPtr.Zero) return "allocation-failed";

            byte[] row = new byte[0x14];
            BitConverter.GetBytes((uint) list.ToInt64()).CopyTo(row, 0x00);
            BitConverter.GetBytes((uint) controlId).CopyTo(row, 0x04);
            BitConverter.GetBytes(unchecked((uint) code)).CopyTo(row, 0x08);
            BitConverter.GetBytes(unchecked((uint) item)).CopyTo(row, 0x0c);
            BitConverter.GetBytes(unchecked((uint) subItem)).CopyTo(row, 0x10);
            UIntPtr written;
            if (!WriteProcessMemory(
                    process, remote, row, new UIntPtr((uint) row.Length),
                    out written) || written.ToUInt64() != (ulong) row.Length) {
                return "write-failed";
            }

            if (post) {
                if (!PostMessage(
                        parent, 0x004eU, new UIntPtr((uint) controlId),
                        remote)) {
                    return "send-failed:" + Marshal.GetLastWin32Error();
                }
                remote = IntPtr.Zero;
                return "sent";
            }

            UIntPtr result;
            IntPtr sent = SendMessageTimeout(
                parent, 0x004eU, new UIntPtr((uint) controlId), remote,
                SMTO_ABORTIFHUNG, timeout, out result);
            if (sent == IntPtr.Zero) {
                return "send-failed:" + Marshal.GetLastWin32Error() + ":" +
                    list.ToInt64().ToString("X") + ":" +
                    parent.ToInt64().ToString("X");
            }
            return printResult ? result.ToUInt32().ToString() : "sent";
        } finally {
            if (remote != IntPtr.Zero) {
                VirtualFreeEx(process, remote, UIntPtr.Zero, MEM_RELEASE);
            }
            CloseHandle(process);
        }
    }

    public static string SelectItem(
            uint processId, int controlId, int item, uint timeout,
            bool printResult) {
        IntPtr list = FindList(processId, controlId);
        if (list == IntPtr.Zero) return "control-not-found";

        IntPtr process = OpenProcess(
            PROCESS_VM_OPERATION | PROCESS_VM_READ | PROCESS_VM_WRITE,
            false, processId);
        if (process == IntPtr.Zero) return "process-open-failed";
        IntPtr remote = IntPtr.Zero;
        try {
            remote = VirtualAllocEx(
                process, IntPtr.Zero, new UIntPtr(0x1c),
                MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (remote == IntPtr.Zero) return "allocation-failed";

            byte[] state = new byte[0x1c];
            BitConverter.GetBytes(0x8U).CopyTo(state, 0x00);
            BitConverter.GetBytes(unchecked((uint) item)).CopyTo(state, 0x04);
            BitConverter.GetBytes(0U).CopyTo(state, 0x08);
            BitConverter.GetBytes(0x3U).CopyTo(state, 0x0c);
            BitConverter.GetBytes(0x3U).CopyTo(state, 0x10);
            UIntPtr written;
            if (!WriteProcessMemory(
                    process, remote, state, new UIntPtr((uint) state.Length),
                    out written) || written.ToUInt64() != (ulong) state.Length) {
                return "write-failed";
            }

            UIntPtr result;
            IntPtr sent = SendMessageTimeout(
                list, 0x102bU, new UIntPtr(unchecked((uint) item)), remote,
                SMTO_ABORTIFHUNG, timeout, out result);
            if (sent == IntPtr.Zero) {
                return "send-failed:" + Marshal.GetLastWin32Error() + ":" +
                    list.ToInt64().ToString("X");
            }
            return printResult ? result.ToUInt32().ToString() : "sent";
        } finally {
            if (remote != IntPtr.Zero) {
                VirtualFreeEx(process, remote, UIntPtr.Zero, MEM_RELEASE);
            }
            CloseHandle(process);
        }
    }

    public static string GetItemBounds(
            uint processId, int controlId, int item, uint timeout) {
        IntPtr list = FindList(processId, controlId);
        if (list == IntPtr.Zero) return "control-not-found";

        IntPtr process = OpenProcess(
            PROCESS_VM_OPERATION | PROCESS_VM_READ | PROCESS_VM_WRITE,
            false, processId);
        if (process == IntPtr.Zero) return "process-open-failed";
        IntPtr remote = IntPtr.Zero;
        try {
            remote = VirtualAllocEx(
                process, IntPtr.Zero, new UIntPtr(0x10),
                MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (remote == IntPtr.Zero) return "allocation-failed";

            byte[] rectangle = new byte[0x10];
            UIntPtr transferred;
            if (!WriteProcessMemory(
                    process, remote, rectangle, new UIntPtr(0x10),
                    out transferred)) {
                return "write-failed:" + Marshal.GetLastWin32Error();
            }
            UIntPtr sendResult;
            IntPtr sent = SendMessageTimeout(
                list, 0x100eU, new UIntPtr(unchecked((uint) item)), remote,
                SMTO_ABORTIFHUNG, timeout, out sendResult);
            if (sent == IntPtr.Zero) {
                return "send-failed:" + Marshal.GetLastWin32Error();
            }
            if (!ReadProcessMemory(
                    process, remote, rectangle, new UIntPtr(0x10),
                    out transferred)) {
                return "read-failed:" + Marshal.GetLastWin32Error();
            }
            return String.Format(
                "{0},{1},{2},{3}",
                BitConverter.ToInt32(rectangle, 0x00),
                BitConverter.ToInt32(rectangle, 0x04),
                BitConverter.ToInt32(rectangle, 0x08),
                BitConverter.ToInt32(rectangle, 0x0c));
        } finally {
            if (remote != IntPtr.Zero) {
                VirtualFreeEx(process, remote, UIntPtr.Zero, MEM_RELEASE);
            }
            CloseHandle(process);
        }
    }
}
"@
    if ($GetItemRect) {
        [HiddenDesktopNotify]::GetItemBounds(
            [uint32] $ProcessId, $ListControlId, $Item,
            [uint32] $TimeoutMilliseconds)
    } elseif ($SetSelectedItem) {
        [HiddenDesktopNotify]::SelectItem(
            [uint32] $ProcessId, $ListControlId, $Item,
            [uint32] $TimeoutMilliseconds, $PrintResult.IsPresent)
    } else {
        [HiddenDesktopNotify]::Send(
            [uint32] $ProcessId, $ListControlId, $NotificationCode, $Item,
            $SubItem, [uint32] $TimeoutMilliseconds, $Post.IsPresent,
            $PrintResult.IsPresent)
    }
    exit $LASTEXITCODE
}

if ([string]::IsNullOrEmpty($DesktopName)) {
    throw 'DesktopName is required'
}
if (-not (Get-Process -Id $ProcessId -ErrorAction SilentlyContinue)) {
    throw 'target process is not running'
}

$launcher = Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'
$powershell = Join-Path $PSHOME 'powershell.exe'
$workerArguments = @(
    '-NoProfile', '-ExecutionPolicy', 'Bypass',
    '-File', $PSCommandPath, '-Worker', '-ProcessId', $ProcessId,
    '-ListControlId', $ListControlId,
    '-NotificationCode', $NotificationCode, '-Item', $Item,
    '-SubItem', $SubItem, '-TimeoutMilliseconds', $TimeoutMilliseconds
)
if ($SetSelectedItem) { $workerArguments += '-SetSelectedItem' }
if ($Post) { $workerArguments += '-Post' }
if ($GetItemRect) { $workerArguments += '-GetItemRect' }
if ($PrintResult) { $workerArguments += '-PrintResult' }
& $launcher `
    -Executable $powershell `
    -ArgumentsBase64 '' `
    -WorkingDirectory $PSScriptRoot `
    -DesktopName $DesktopName `
    @workerArguments
