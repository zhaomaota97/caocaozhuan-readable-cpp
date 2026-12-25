param(
    [Parameter(Mandatory = $true, ValueFromRemainingArguments = $true)]
    [int[]] $ProcessId,
    [int] $WaitSeconds = 0,
    [switch] $AllowNoSession,
    [switch] $Continuous,
    [switch] $IncludeDescendants
)

$ErrorActionPreference = 'Stop'

Add-Type -TypeDefinition @'
using System;
using System.Runtime.InteropServices;

[ComImport]
[Guid("BCDE0395-E52F-467C-8E3D-C4579291692E")]
internal class MMDeviceEnumeratorComObject { }

[ComImport]
[Guid("A95664D2-9614-4F35-A746-DE8DB63617E6")]
[InterfaceType(ComInterfaceType.InterfaceIsIUnknown)]
internal interface IMMDeviceEnumerator {
    [PreserveSig] int EnumAudioEndpoints(int dataFlow, int stateMask, out IntPtr devices);
    [PreserveSig] int GetDefaultAudioEndpoint(int dataFlow, int role, out IMMDevice endpoint);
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
    public static int Mute(int[] processIds) {
        var ids = new System.Collections.Generic.HashSet<uint>();
        foreach (int processId in processIds) ids.Add((uint)processId);
        int muted = 0;
        var enumerator = (IMMDeviceEnumerator)(new MMDeviceEnumeratorComObject());
        IMMDevice device;
        int hr = enumerator.GetDefaultAudioEndpoint(0, 0, out device);
        if (hr != 0) return 0;
        Guid managerId = typeof(IAudioSessionManager2).GUID;
        object managerObject;
        hr = device.Activate(ref managerId, 1, IntPtr.Zero, out managerObject);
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
}
'@

$deadline = (Get-Date).AddSeconds($WaitSeconds)
$reported = $false
do {
    $targetIds = @($ProcessId)
    if ($IncludeDescendants) {
        $processes = @(Get-CimInstance Win32_Process |
            Select-Object ProcessId, ParentProcessId)
        $expanded = [System.Collections.Generic.HashSet[int]]::new()
        foreach ($rootId in $ProcessId) {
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
    }
    $activeIds = @($targetIds | Where-Object {
        Get-Process -Id $_ -ErrorAction SilentlyContinue
    })
    if ($Continuous -and $activeIds.Count -eq 0) {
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
    if (-not $Continuous -and (Get-Date) -ge $deadline) { break }
    Start-Sleep -Milliseconds 250
} while ($true)
if (-not $Continuous -and -not $reported) {
    if ($AllowNoSession) {
        Write-Output 'No active audio session; native audio is disabled.'
        exit 0
    }
    Write-Error "No active audio session was muted."
    exit 1
}
