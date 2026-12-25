param(
    [int[]] $ProcessId = @(),
    [string[]] $WatchProcessName = @(),
    [int] $WaitSeconds = 0,
    [switch] $AllowNoSession,
    [switch] $Continuous,
    [switch] $IncludeDescendants,
    [switch] $WaitForProcess,
    [string] $ReadyFile,
    [string] $ProcessIdFile,
    [string[]] $WatchDirectory = @(),
    [ValidateRange(10, 5000)]
    [int] $PollMilliseconds = 25
)

$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;
using System.Text;

[ComImport]
[Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")]
internal class MMDeviceEnumeratorComObject { }

[ComImport]
[Guid("A95664D2-9614-4F35-A746-DE8DB63617E6")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IMMDeviceEnumerator {
    [PreserveSig] int EnumAudioEndpoints(int dataFlow, int stateMask, out IMMDeviceCollection devices);
    [PreserveSig] int GetDefaultAudioEndpoint(int dataFlow, int role, out IMMDevice endpoint);
}

[ComImport]
[Guid("0BD7A1BE-7A1A-44DB-8397-CC5392387B5E")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IMMDeviceCollection {
    [PreserveSig] int GetCount(out int count);
    [PreserveSig] int Item(int index, out IMMDevice device);
}

[ComImport]
[Guid("D666063F-1587-4E43-81F1-B948E807363F")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IMMDevice {
    [PreserveSig] int Activate(
        ref Guid interfaceId,
        uint classContext,
        IntPtr activationParams,
        [MarshalAs(UnmanagedType.IUnknown)] out object instance);
}

[ComImport]
[Guid("77AA99A0-1BD6-484F-8BC7-2C654C9A9B6F")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IAudioSessionManager2 {
    [PreserveSig] int GetAudioSessionControl(
        ref Guid sessionId, uint streamFlags, out IntPtr sessionControl);
    [PreserveSig] int GetSimpleAudioVolume(
        ref Guid sessionId, uint streamFlags, out ISimpleAudioVolume volume);
    [PreserveSig] int GetSessionEnumerator(out IAudioSessionEnumerator sessions);
    [PreserveSig] int RegisterSessionNotification(IntPtr notification);
    [PreserveSig] int UnregisterSessionNotification(IntPtr notification);
    [PreserveSig] int RegisterDuckNotification(IntPtr sessionId, IntPtr notification);
    [PreserveSig] int UnregisterDuckNotification(IntPtr notification);
}

[ComImport]
[Guid("E2F5BB11-0570-40CA-ACDD-3AA01277DEE8")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IAudioSessionEnumerator {
    [PreserveSig] int GetCount(out int count);
    [PreserveSig] int GetSession(int index, out IAudioSessionControl session);
}

[ComImport]
[Guid("F4B1A599-7266-4319-A8CA-E70ACB11E8CD")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IAudioSessionControl {
    [PreserveSig] int GetState(out int state);
    [PreserveSig] int GetDisplayName([MarshalAs(UnmanagedType.LPWStr)] out string name);
    [PreserveSig] int SetDisplayName([MarshalAs(UnmanagedType.LPWStr)] string name, ref Guid eventContext);
    [PreserveSig] int GetIconPath([MarshalAs(UnmanagedType.LPWStr)] out string path);
    [PreserveSig] int SetIconPath([MarshalAs(UnmanagedType.LPWStr)] string path, ref Guid eventContext);
    [PreserveSig] int GetGroupingParam(out Guid groupingId);
    [PreserveSig] int SetGroupingParam(ref Guid groupingId, ref Guid eventContext);
    [PreserveSig] int RegisterAudioSessionNotification(IntPtr notification);
    [PreserveSig] int UnregisterAudioSessionNotification(IntPtr notification);
}

[ComImport]
[Guid("BFB7FF88-7239-4FC9-8FA2-07C950BE9C6D")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IAudioSessionControl2 {
    [PreserveSig] int GetState(out int state);
    [PreserveSig] int GetDisplayName([MarshalAs(UnmanagedType.LPWStr)] out string name);
    [PreserveSig] int SetDisplayName([MarshalAs(UnmanagedType.LPWStr)] string name, ref Guid eventContext);
    [PreserveSig] int GetIconPath([MarshalAs(UnmanagedType.LPWStr)] out string path);
    [PreserveSig] int SetIconPath([MarshalAs(UnmanagedType.LPWStr)] string path, ref Guid eventContext);
    [PreserveSig] int GetGroupingParam(out Guid groupingId);
    [PreserveSig] int SetGroupingParam(ref Guid groupingId, ref Guid eventContext);
    [PreserveSig] int RegisterAudioSessionNotification(IntPtr notification);
    [PreserveSig] int UnregisterAudioSessionNotification(IntPtr notification);
    [PreserveSig] int GetSessionIdentifier([MarshalAs(UnmanagedType.LPWStr)] out string identifier);
    [PreserveSig] int GetSessionInstanceIdentifier([MarshalAs(UnmanagedType.LPWStr)] out string identifier);
    [PreserveSig] int GetProcessId(out uint processId);
    [PreserveSig] int IsSystemSoundsSession();
    [PreserveSig] int SetDuckingPreference(bool enableDucking);
}

[ComImport]
[Guid("87CE5498-68D6-44E5-9215-6DA47EF883D8")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface ISimpleAudioVolume {
    [PreserveSig] int SetMasterVolume(float level, ref Guid eventContext);
    [PreserveSig] int GetMasterVolume(out float level);
    [PreserveSig] int SetMute(bool mute, ref Guid eventContext);
    [PreserveSig] int GetMute(out bool mute);
}

public static class ProcessAudioMuter {
    private const uint PROCESS_QUERY_LIMITED_INFORMATION = 0x1000;

    [DllImport("psapi.dll", SetLastError = true)]
    private static extern bool EnumProcesses(
        [Out] int[] processIds, int byteCount, out int returnedBytes);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern IntPtr OpenProcess(
        uint desiredAccess, bool inheritHandle, int processId);
    [DllImport("kernel32.dll", CharSet = CharSet.Unicode, SetLastError = true)]
    private static extern bool QueryFullProcessImageNameW(
        IntPtr process, uint flags, StringBuilder path, ref int size);
    [DllImport("kernel32.dll", SetLastError = true)]
    private static extern bool CloseHandle(IntPtr handle);

    public static int[] FindAudioProcesses(string helperName, string directory) {
        int[] processIds = new int[8192];
        int returnedBytes;
        if (!EnumProcesses(processIds, processIds.Length * 4, out returnedBytes))
            throw new System.ComponentModel.Win32Exception(
                Marshal.GetLastWin32Error(), "EnumProcesses failed");
        int count = returnedBytes / 4;
        string helper = System.IO.Path.GetFileNameWithoutExtension(helperName ?? "");
        string root = String.IsNullOrEmpty(directory)
            ? "" : System.IO.Path.GetFullPath(directory).TrimEnd('\\', '/') +
                System.IO.Path.DirectorySeparatorChar;
        var matches = new System.Collections.Generic.List<int>();
        for (int index = 0; index < count; ++index) {
            int processId = processIds[index];
            if (processId == 0) continue;
            IntPtr process = OpenProcess(
                PROCESS_QUERY_LIMITED_INFORMATION, false, processId);
            if (process == IntPtr.Zero) continue;
            try {
                var path = new StringBuilder(32768);
                int length = path.Capacity;
                if (!QueryFullProcessImageNameW(process, 0, path, ref length)) continue;
                string imagePath = path.ToString();
                bool nameMatches = helper.Length != 0 && String.Equals(
                    System.IO.Path.GetFileNameWithoutExtension(imagePath),
                    helper, StringComparison.OrdinalIgnoreCase);
                bool directoryMatches = root.Length != 0 &&
                    imagePath.StartsWith(root, StringComparison.OrdinalIgnoreCase);
                if (nameMatches || directoryMatches) matches.Add(processId);
            } finally {
                CloseHandle(process);
            }
        }
        return matches.ToArray();
    }

    private static int MuteDevice(IMMDevice device, System.Collections.Generic.HashSet<uint> ids) {
        int muted = 0;
        Guid managerId = typeof(IAudioSessionManager2).GUID;
        object managerObject;
        int hr = device.Activate(ref managerId, 1, IntPtr.Zero, out managerObject);
        if (hr != 0) return 0;
        var manager = (IAudioSessionManager2)managerObject;
        IAudioSessionEnumerator sessions;
        hr = manager.GetSessionEnumerator(out sessions);
        if (hr != 0) return 0;
        int count;
        sessions.GetCount(out count);
        for (int index = 0; index < count; ++index) {
            IAudioSessionControl control;
            if (sessions.GetSession(index, out control) != 0) continue;
            uint owner;
            if (((IAudioSessionControl2)control).GetProcessId(out owner) != 0) continue;
            if (!ids.Contains(owner)) continue;
            Guid context = Guid.Empty;
            if (((ISimpleAudioVolume)control).SetMute(true, ref context) == 0) ++muted;
        }
        return muted;
    }

    public static int Mute(int[] processIds) {
        var ids = new System.Collections.Generic.HashSet<uint>();
        foreach (int processId in processIds) ids.Add((uint)processId);
        var enumerator = (IMMDeviceEnumerator)(new MMDeviceEnumeratorComObject());
        IMMDeviceCollection devices;
        int hr = enumerator.EnumAudioEndpoints(0, 1, out devices);
        if (hr != 0) return 0;
        int count;
        if (devices.GetCount(out count) != 0) return 0;
        int muted = 0;
        for (int index = 0; index < count; ++index) {
            IMMDevice device;
            if (devices.Item(index, out device) == 0) {
                muted += MuteDevice(device, ids);
            }
        }
        return muted;
    }

}
'@

if ($ReadyFile) {
    Set-Content -LiteralPath $ReadyFile -Value $PID -Encoding ASCII
}
$fastWatchDeadline = [datetime]::MinValue
if ($ProcessIdFile) {
    while (-not (Test-Path -LiteralPath $ProcessIdFile)) {
        Start-Sleep -Milliseconds $PollMilliseconds
    }
    $fileProcessId = [int] (Get-Content -LiteralPath $ProcessIdFile -Raw)
    if ($fileProcessId -le 0) {
        throw "Invalid process ID in $ProcessIdFile"
    }
    $ProcessId = @($fileProcessId)
    $fastWatchDeadline = (Get-Date).AddSeconds(5)
}

$deadline = (Get-Date).AddSeconds($WaitSeconds)
$reported = $false
$rootProcessSeen = $false
do {
    $rootIds = @($ProcessId | Where-Object {
        try {
            [Diagnostics.Process]::GetProcessById([int] $_).Id
        } catch {
        }
    })
    if ($WatchProcessName.Count -ne 0) {
        $normalizedNames = @($WatchProcessName | ForEach-Object {
            [IO.Path]::GetFileNameWithoutExtension($_)
        })
        foreach ($name in $normalizedNames) {
            $rootIds += @(
                [Diagnostics.Process]::GetProcessesByName($name) |
                    ForEach-Object { $_.Id })
        }
    }
    $rootIds = @($rootIds | Sort-Object -Unique)
    if ($rootIds.Count -ne 0) {
        $rootProcessSeen = $true
    }

    $targetIds = @($rootIds)
    if ($WatchDirectory.Count -ne 0) {
        foreach ($directory in $WatchDirectory) {
            $targetIds += [ProcessAudioMuter]::FindAudioProcesses(
                'mp3serv.dat', $directory)
        }
    } elseif ($IncludeDescendants) {
        $processes = @(Get-CimInstance Win32_Process |
            Select-Object ProcessId, ParentProcessId, Name)
        $expanded = [System.Collections.Generic.HashSet[int]]::new()
        foreach ($rootId in $rootIds) {
            [void] $expanded.Add([int] $rootId)
        }
        do {
            $added = $false
            foreach ($process in $processes) {
                if ($expanded.Contains([int] $process.ParentProcessId) -and
                        -not $expanded.Contains([int] $process.ProcessId)) {
                    [void] $expanded.Add([int] $process.ProcessId)
                    $added = $true
                }
            }
        } while ($added)
        $targetIds = @($expanded)
        $targetIds += @($processes | Where-Object {
            [IO.Path]::GetFileNameWithoutExtension($_.Name) -eq 'mp3serv'
        } | ForEach-Object { [int] $_.ProcessId })
    }
    $activeIds = @($targetIds | Sort-Object -Unique)
    $exitAfterMute = $Continuous -and $rootIds.Count -eq 0
    if ($Continuous -and $activeIds.Count -eq 0) {
        if ($WaitForProcess -and -not $rootProcessSeen) {
            Start-Sleep -Milliseconds $PollMilliseconds
            continue
        }
        exit 0
    }
    $muted = [ProcessAudioMuter]::Mute($activeIds)
    if ($muted -gt 0) {
        if (-not $reported) {
            Write-Output "Muted $muted audio session(s)."
            $reported = $true
        }
        if (-not $Continuous) { break }
    }
    if ($exitAfterMute) { exit 0 }
    if (-not $Continuous -and (Get-Date) -ge $deadline) { break }
    $effectivePollMilliseconds = if ((Get-Date) -lt $fastWatchDeadline) {
        $PollMilliseconds
    } else {
        [Math]::Max($PollMilliseconds, 250)
    }
    Start-Sleep -Milliseconds $effectivePollMilliseconds
} while ($true)
if (-not $Continuous -and -not $reported) {
    if ($AllowNoSession) {
        Write-Output 'No active audio session; native audio is disabled.'
        exit 0
    }
    Write-Error "No active audio session was muted."
    exit 1
}
