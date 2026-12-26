param(
    [Parameter(Mandatory = $true)]
    [string] $Executable,
    [string] $ArgumentsBase64,
    [string] $WorkingDirectory,
    [string] $DesktopName,
    [switch] $CreateDesktop,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $Arguments
)

$ErrorActionPreference = 'Stop'
$resolvedExecutable = (Resolve-Path -LiteralPath $Executable).Path
if (-not $WorkingDirectory) {
    $WorkingDirectory = Split-Path -Parent $resolvedExecutable
}
$WorkingDirectory = (Resolve-Path -LiteralPath $WorkingDirectory).Path
if ($ArgumentsBase64) {
    $Arguments = @($ArgumentsBase64.Split('|') | ForEach-Object {
        if ($_.Length -eq 0) { return }
        [Text.Encoding]::UTF8.GetString([Convert]::FromBase64String($_))
    })
}

function ConvertTo-CommandLineArgument([string] $value) {
    if ($null -eq $value -or $value.Length -eq 0) {
        return '""'
    }
    if ($value -notmatch '[\s"]') {
        return $value
    }

    $builder = [System.Text.StringBuilder]::new()
    [void] $builder.Append('"')
    $backslashCount = 0
    foreach ($character in $value.ToCharArray()) {
        if ($character -eq '\') {
            ++$backslashCount
            continue
        }
        if ($character -eq '"') {
            [void] $builder.Append(('\' * (2 * $backslashCount + 1)))
            [void] $builder.Append('"')
        } else {
            [void] $builder.Append(('\' * $backslashCount))
            [void] $builder.Append($character)
        }
        $backslashCount = 0
    }
    [void] $builder.Append(('\' * (2 * $backslashCount)))
    [void] $builder.Append('"')
    return $builder.ToString()
}

Add-Type -TypeDefinition @'
using System;
using System.ComponentModel;
using System.Runtime.InteropServices;
public static class HiddenDesktopLauncher {
    private const uint GENERIC_ALL = 0x10000000;
    private const uint CREATE_NEW_PROCESS_GROUP = 0x00000200;
    private const uint CREATE_UNICODE_ENVIRONMENT = 0x00000400;
    private const uint CREATE_NO_WINDOW = 0x08000000;
    private const uint BELOW_NORMAL_PRIORITY_CLASS = 0x00004000;
    private const uint STARTF_USESTDHANDLES = 0x00000100;
    private const uint HANDLE_FLAG_INHERIT = 0x00000001;
    [StructLayout(LayoutKind.Sequential, CharSet = CharSet.Unicode)]
    private struct STARTUPINFO {
        public int cb;
        public string lpReserved;
        public string lpDesktop;
        public string lpTitle;
        public int dwX;
        public int dwY;
        public int dwXSize;
        public int dwYSize;
        public int dwXCountChars;
        public int dwYCountChars;
        public int dwFillAttribute;
        public int dwFlags;
        public short wShowWindow;
        public short cbReserved2;
        public IntPtr lpReserved2;
        public IntPtr hStdInput;
        public IntPtr hStdOutput;
        public IntPtr hStdError;
    }
    [StructLayout(LayoutKind.Sequential)]
    private struct PROCESS_INFORMATION {
        public IntPtr hProcess;
        public IntPtr hThread;
        public uint dwProcessId;
        public uint dwThreadId;
    }
    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr CreateDesktop(
        string desktop, IntPtr device, IntPtr deviceMode,
        uint flags, uint access, IntPtr attributes);
    [DllImport("user32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern IntPtr OpenDesktop(
        string desktop, uint flags, bool inherit, uint access);
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern bool CreateProcess(
        string application, string commandLine,
        IntPtr processAttributes, IntPtr threadAttributes,
        bool inheritHandles, uint creationFlags, IntPtr environment,
        string currentDirectory, ref STARTUPINFO startup,
        out PROCESS_INFORMATION process);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool CloseHandle(IntPtr handle);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool SetPriorityClass(IntPtr process, uint priorityClass);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern IntPtr GetStdHandle(int handleType);
    [DllImport("kernel32.dll")]
    private static extern uint SetErrorMode(uint mode);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool SetHandleInformation(
        IntPtr handle, uint mask, uint flags);
    public static int Launch(
        string application, string commandLine,
        string workingDirectory, string desktopName,
        bool createDesktop) {
        IntPtr desktop = createDesktop
            ? CreateDesktop(
                desktopName, IntPtr.Zero, IntPtr.Zero, 0, GENERIC_ALL,
                IntPtr.Zero)
            : OpenDesktop(desktopName, 0, false, GENERIC_ALL);
        if (desktop == IntPtr.Zero) {
            throw new Win32Exception(
                Marshal.GetLastWin32Error(), "Create or open desktop failed");
        }
        var startup = new STARTUPINFO();
        startup.cb = Marshal.SizeOf(typeof(STARTUPINFO));
        startup.lpDesktop = @"WinSta0\" + desktopName;
        startup.hStdInput = GetStdHandle(-10);
        startup.hStdOutput = GetStdHandle(-11);
        startup.hStdError = GetStdHandle(-12);
        SetHandleInformation(
            startup.hStdInput, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
        SetHandleInformation(
            startup.hStdOutput, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
        SetHandleInformation(
            startup.hStdError, HANDLE_FLAG_INHERIT, HANDLE_FLAG_INHERIT);
        startup.dwFlags = (int) STARTF_USESTDHANDLES;
        PROCESS_INFORMATION process;
        const uint silentErrors = 0x0001 | 0x0002 | 0x8000;
        uint previousErrorMode = SetErrorMode(silentErrors);
        bool created = CreateProcess(
            application, commandLine, IntPtr.Zero, IntPtr.Zero,
            true, CREATE_NEW_PROCESS_GROUP | CREATE_UNICODE_ENVIRONMENT |
                CREATE_NO_WINDOW, IntPtr.Zero, workingDirectory,
            ref startup, out process);
        SetErrorMode(previousErrorMode);
        if (!created) {
            throw new Win32Exception(
                Marshal.GetLastWin32Error(), "CreateProcess failed");
        }
        if (!SetPriorityClass(process.hProcess, BELOW_NORMAL_PRIORITY_CLASS)) {
            int error = Marshal.GetLastWin32Error();
            CloseHandle(process.hThread);
            CloseHandle(process.hProcess);
            throw new Win32Exception(
                error, "SetPriorityClass failed");
        }
        CloseHandle(process.hThread);
        CloseHandle(process.hProcess);
        return (int) process.dwProcessId;
    }
}
'@

$createDesktop = $CreateDesktop -or [string]::IsNullOrEmpty($DesktopName)
if ([string]::IsNullOrEmpty($DesktopName)) {
    $DesktopName = 'CaoCaoBackground-' + [guid]::NewGuid().ToString('N')
}
$commandLine = @(
    ConvertTo-CommandLineArgument $resolvedExecutable
    $Arguments | ForEach-Object { ConvertTo-CommandLineArgument $_ }
) -join ' '
$processId = [HiddenDesktopLauncher]::Launch(
    $resolvedExecutable, $commandLine, $WorkingDirectory, $DesktopName,
    $createDesktop)
Write-Output $processId
[Console]::Out.Flush()
$process = Get-Process -Id $processId
Wait-Process -Id $processId -ErrorAction SilentlyContinue
$process.Refresh()
if ($process.HasExited) { exit $process.ExitCode }
exit 1
