param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [string] $DesktopPrefix = 'CaoCaoBackground-'
)

$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Collections.Generic;
using System.Runtime.InteropServices;
using System.Text;

public static class CaoCaoWindowAudit {
    private const uint DesktopReadObjects = 0x0001;
    private const uint DesktopEnumerate = 0x0040;
    private delegate bool EnumDesktopProc(IntPtr desktop, IntPtr parameter);
    private delegate bool EnumWindowProc(IntPtr window, IntPtr parameter);

    [StructLayout(LayoutKind.Sequential)]
    private struct Rect {
        public int Left;
        public int Top;
        public int Right;
        public int Bottom;
    }

    [StructLayout(LayoutKind.Sequential)]
    private struct Point {
        public int X;
        public int Y;
    }

    [DllImport("user32.dll", SetLastError = true)]
    private static extern IntPtr GetProcessWindowStation();

    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern bool EnumDesktops(
        IntPtr station, EnumDesktopProc callback, IntPtr parameter);

    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr OpenDesktop(
        string name, uint flags, bool inherit, uint access);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool CloseDesktop(IntPtr desktop);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool EnumDesktopWindows(
        IntPtr desktop, EnumWindowProc callback, IntPtr parameter);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern bool EnumChildWindows(
        IntPtr parent, EnumWindowProc callback, IntPtr parameter);

    [DllImport("user32.dll", SetLastError = true)]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);

    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern int GetWindowText(
        IntPtr window, StringBuilder text, int count);

    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern int GetClassName(
        IntPtr window, StringBuilder text, int count);

    [DllImport("user32.dll")]
    private static extern bool IsWindowVisible(IntPtr window);

    [DllImport("user32.dll")]
    private static extern bool GetWindowRect(IntPtr window, out Rect rect);

    [DllImport("user32.dll")]
    private static extern bool GetClientRect(IntPtr window, out Rect rect);

    [DllImport("user32.dll")]
    private static extern bool ClientToScreen(
        IntPtr window, ref Point point);

    [DllImport("user32.dll", EntryPoint = "GetWindowLongW")]
    private static extern int GetWindowLong(IntPtr window, int index);

    [DllImport("user32.dll", EntryPoint = "GetClassLongW")]
    private static extern uint GetClassLong(IntPtr window, int index);

    [DllImport("user32.dll")]
    private static extern uint GetDpiForWindow(IntPtr window);

    [DllImport("user32.dll")]
    private static extern IntPtr GetWindowDpiAwarenessContext(
        IntPtr window);

    [DllImport("user32.dll")]
    private static extern int GetAwarenessFromDpiAwarenessContext(
        IntPtr context);

    [DllImport("user32.dll")]
    private static extern IntPtr GetDlgCtrlID(IntPtr window);

    [DllImport("user32.dll", CharSet = CharSet.Unicode)]
    private static extern IntPtr SendMessageTimeout(
        IntPtr window, uint message, UIntPtr wParam, IntPtr lParam,
        uint flags, uint timeout, out UIntPtr result);

    private static string Text(IntPtr window) {
        var text = new StringBuilder(2048);
        GetWindowText(window, text, text.Capacity);
        return text.ToString();
    }

    private static string ClassName(IntPtr window) {
        var text = new StringBuilder(512);
        GetClassName(window, text, text.Capacity);
        return text.ToString();
    }

    private static long ListItemCount(IntPtr window, string className) {
        var listClass = new string(new[] {
            'S', 'y', 's', 'L', 'i', 's', 't', 'V', 'i', 'e', 'w', '3', '2' });
        if (!String.Equals(className, listClass, StringComparison.Ordinal)) {
            return -1;
        }
        UIntPtr result;
        IntPtr sent = SendMessageTimeout(
            window, 0x1004, UIntPtr.Zero, IntPtr.Zero,
            0x0002, 1000, out result);
        return sent == IntPtr.Zero ? -1 : (long) result.ToUInt64();
    }

    private static long ListSelectedItem(IntPtr window, string className) {
        var listClass = new string(new[] {
            'S', 'y', 's', 'L', 'i', 's', 't', 'V', 'i', 'e', 'w', '3', '2' });
        if (!String.Equals(className, listClass, StringComparison.Ordinal)) {
            return -1;
        }
        UIntPtr result;
        IntPtr sent = SendMessageTimeout(
            window, 0x100C, new UIntPtr(unchecked((uint) -1)),
            new IntPtr(0x0002), 0x0002, 1000, out result);
        return sent == IntPtr.Zero ? -1 : (long) result.ToUInt64();
    }

    public static string[] Audit(uint processId, string desktopPrefix) {
        var lines = new List<string>();
        EnumDesktops(GetProcessWindowStation(),
            delegate(IntPtr namePointer, IntPtr unused) {
                string desktopName = Marshal.PtrToStringUni(namePointer);
                if (desktopName == null ||
                        !desktopName.StartsWith(
                            desktopPrefix, StringComparison.Ordinal)) {
                    return true;
                }
                IntPtr desktop = OpenDesktop(
                    desktopName, 0, false,
                    DesktopReadObjects | DesktopEnumerate);
                if (desktop == IntPtr.Zero) return true;
                var owned = new List<IntPtr>();
                EnumDesktopWindows(desktop,
                    delegate(IntPtr window, IntPtr unusedWindow) {
                        uint owner;
                        GetWindowThreadProcessId(window, out owner);
                        if (owner == processId) owned.Add(window);
                        return true;
                    }, IntPtr.Zero);
                if (owned.Count != 0) {
                    lines.Add("desktop=" + desktopName +
                        " owned=" + owned.Count);
                    foreach (IntPtr window in owned) {
                        Rect rect;
                        Rect client;
                        Point clientOrigin = new Point();
                        GetWindowRect(window, out rect);
                        GetClientRect(window, out client);
                        ClientToScreen(window, ref clientOrigin);
                        lines.Add(String.Format(
                            "window={0} class={1} title={2} visible={3} rect={4},{5},{6},{7} client={8}x{9} origin={14},{15} style={10:x8} exstyle={11:x8} classstyle={16:x8} dpi={12} awareness={13} proc={17:x8}",
                            window, ClassName(window), Text(window),
                            IsWindowVisible(window), rect.Left, rect.Top,
                            rect.Right, rect.Bottom,
                            client.Right - client.Left,
                            client.Bottom - client.Top,
                            GetWindowLong(window, -16),
                            GetWindowLong(window, -20),
                            GetDpiForWindow(window),
                            GetAwarenessFromDpiAwarenessContext(
                                GetWindowDpiAwarenessContext(window)),
                            clientOrigin.X, clientOrigin.Y,
                            GetClassLong(window, -26),
                            GetWindowLong(window, -4)));
                        EnumChildWindows(window,
                            delegate(IntPtr child, IntPtr unusedChild) {
                                Rect childRect;
                                GetWindowRect(child, out childRect);
                                string childClass = ClassName(child);
                                lines.Add(String.Format(
                                    "  child={0} id={1} class={2} title={3} visible={4} rect={5},{6},{7},{8} style={9:x8} exstyle={10:x8} proc={11:x8} items={12} selected={13}",
                                    child, GetDlgCtrlID(child),
                                    childClass, Text(child),
                                    IsWindowVisible(child),
                                    childRect.Left, childRect.Top,
                                    childRect.Right, childRect.Bottom,
                                    GetWindowLong(child, -16),
                                    GetWindowLong(child, -20),
                                    GetWindowLong(child, -4),
                                    ListItemCount(child, childClass),
                                    ListSelectedItem(child, childClass)));
                                return true;
                            }, IntPtr.Zero);
                    }
                }
                CloseDesktop(desktop);
                return true;
            }, IntPtr.Zero);
        return lines.ToArray();
    }
}
'@

[CaoCaoWindowAudit]::Audit([uint32] $ProcessId, [string] $DesktopPrefix)
