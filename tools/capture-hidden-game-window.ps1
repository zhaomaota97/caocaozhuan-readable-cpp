param(
    [Parameter(Mandatory = $true)]
    [int] $ProcessId,
    [Parameter(Mandatory = $true)]
    [string] $DesktopName,
    [Parameter(Mandatory = $true)]
    [string] $OutputPath,
    [int] $Width = 640,
    [int] $Height = 440,
    [switch] $Worker
)

$ErrorActionPreference = 'Stop'
if ($Worker) {
    Add-Type -AssemblyName System.Drawing
    $drawingAssembly = [System.Drawing.Bitmap].Assembly.Location
    Add-Type -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public static class HiddenWindowCapture {
    private delegate bool EnumWindowProc(IntPtr window, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern bool EnumWindows(
        EnumWindowProc callback, IntPtr parameter);
    [DllImport("user32.dll")]
    private static extern uint GetWindowThreadProcessId(
        IntPtr window, out uint processId);
    [DllImport("user32.dll")]
    private static extern bool GetClientRect(IntPtr window, out Rect rect);
    [DllImport("user32.dll")]
    private static extern bool PrintWindow(
        IntPtr window, IntPtr deviceContext, uint flags);
    [DllImport("user32.dll")]
    private static extern IntPtr GetDC(IntPtr window);
    [DllImport("user32.dll")]
    private static extern int ReleaseDC(IntPtr window, IntPtr deviceContext);
    [DllImport("gdi32.dll")]
    private static extern bool BitBlt(
        IntPtr destination, int x, int y, int width, int height,
        IntPtr source, int sourceX, int sourceY, uint operation);

    private struct Rect {
        public int Left;
        public int Top;
        public int Right;
        public int Bottom;
    }

    public static Bitmap Capture(
        uint processId, int expectedWidth, int expectedHeight) {
        IntPtr gameWindow = IntPtr.Zero;
        EnumWindows(delegate(IntPtr window, IntPtr parameter) {
            uint owner;
            GetWindowThreadProcessId(window, out owner);
            if (owner != processId) return true;
            Rect client;
            if (!GetClientRect(window, out client)) return true;
            if (client.Right == expectedWidth &&
                    client.Bottom == expectedHeight) {
                gameWindow = window;
                return false;
            }
            return true;
        }, IntPtr.Zero);
        if (gameWindow == IntPtr.Zero)
            throw new InvalidOperationException("game window not found");
        Bitmap bitmap = new Bitmap(
            expectedWidth, expectedHeight, PixelFormat.Format32bppArgb);
        IntPtr windowContext = GetDC(gameWindow);
        if (windowContext == IntPtr.Zero)
            throw new InvalidOperationException("GetDC failed");
        using (Graphics graphics = Graphics.FromImage(bitmap)) {
            IntPtr destination = graphics.GetHdc();
            try {
                if (!BitBlt(
                        destination, 0, 0, expectedWidth, expectedHeight,
                        windowContext, 0, 0, 0x00CC0020))
                    throw new InvalidOperationException("BitBlt failed");
            } finally {
                graphics.ReleaseHdc(destination);
            }
        }
        ReleaseDC(gameWindow, windowContext);
        return bitmap;
    }
}
'@ -ReferencedAssemblies $drawingAssembly
    $fullPath = [IO.Path]::GetFullPath($OutputPath)
    $directory = Split-Path -Parent $fullPath
    if ($directory) {
        New-Item -ItemType Directory -Force -Path $directory | Out-Null
    }
    $bitmap = [HiddenWindowCapture]::Capture(
        [uint32] $ProcessId, $Width, $Height)
    try {
        $bitmap.Save(
            $fullPath, [Drawing.Imaging.ImageFormat]::Png)
    } finally {
        $bitmap.Dispose()
    }
    Write-Output $fullPath
    exit 0
}

$launcher = Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'
$powershell = Join-Path $PSHOME 'powershell.exe'
$OutputPath = [IO.Path]::GetFullPath($OutputPath)
& $launcher `
    -Executable $powershell `
    -ArgumentsBase64 '' `
    -WorkingDirectory $PSScriptRoot `
    -DesktopName $DesktopName `
    '-NoProfile' '-ExecutionPolicy' 'Bypass' `
    '-File' $PSCommandPath `
    '-Worker' '-ProcessId' $ProcessId `
    '-DesktopName' $DesktopName '-OutputPath' $OutputPath `
    '-Width' $Width '-Height' $Height
