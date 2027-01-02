[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [ValidateRange(10, 300)]
    [int] $TimeoutSeconds = 90,
    [switch] $ExerciseStory,
    [switch] $ExerciseStoryChoice,
    [switch] $ExerciseUnitAction,
    [switch] $ExerciseAttack,
    [switch] $ExerciseMovement,
    [switch] $ExerciseMovementCancel,
    [switch] $ExercisePlaythrough,
    [switch] $ContinueCampaign,
    [switch] $CaptureBattleCheckpoint,
    [switch] $CaptureBattleCheckpointOnly,
    [switch] $CaptureEnemyMovementCheckpoint,
    [switch] $CaptureEnemyMovementCheckpointOnly,
    [ValidateRange(0, 100)]
    [int] $CapturePlaythroughCheckpointAtRound = 0,
    [switch] $CapturePlaythroughCheckpointOnly,
    [switch] $CaptureVictoryEdgeCheckpointOnly,
    [ValidateRange(0, 9999)]
    [int] $CaptureVictoryEdgeCheckpointHPThreshold = 0,
    [switch] $ExerciseLoadedBattle,
    [switch] $LoadedBattleReadyOnly,
    [switch] $LoadedCheckpointOnly,
    [ValidateRange(2, 60)]
    [int] $LoadedCheckpointWaitSeconds = 10,
    [string] $ExpectedLoadedCommandPrefix = '',
    [switch] $LoadedBattleUnitActionOnly,
    [switch] $LoadedBattleMovementCancelOnly,
    [switch] $LoadedBattleAttackOnly,
    [switch] $LoadedBattleVictoryBoundaryOnly,
    [switch] $CaptureLoadedAttackCheckpoint,
    [switch] $LoadedBattleEnemyRoundOverlapOnly,
    [switch] $LoadedBattleEnemyRoundSweep,
    [switch] $AllowStationaryEnemyRound,
    [ValidateRange(5, 300)]
    [int] $LoadedBattleReadyTimeoutSeconds = 30,
    [ValidateRange(10, 600)]
    [int] $LoadedBattleEnemyRoundTimeoutSeconds = 120,
    [ValidateRange(60, 14400)]
    [int] $PlaythroughTimeoutSeconds = 900,
    [ValidateRange(5, 120)]
    [int] $PlaythroughStallTimeoutSeconds = 20,
    [switch] $ExerciseEnvironmentDialog,
    [switch] $ExerciseLoadProgressDialog,
    [switch] $ExerciseLoadGame,
    [ValidateRange(0, 9)]
    [int] $LoadSlotIndex = 0,
    # A full loaded-save playthrough must identify the campaign scenario in
    # the evidence record. The save selector index is a UI row, not a stage
    # number, so the audit matrix cannot infer this value reliably.
    [ValidateRange(-1, 57)]
    [int] $EvidenceScenarioIndex = -1,
    [switch] $ExerciseSaveGame,
    [switch] $ExerciseInformationMenus,
    [switch] $ExerciseApplicationMenuExtensions,
    [ValidateRange(1, 2000)]
    [int] $StoryClicks = 1000,
    [ValidateRange(1, 32)]
    [int] $StoryClickRetryLimit = 6,
    [ValidateRange(5, 300)]
    [int] $StoryStallSeconds = 30,
    # Leave the objective list empty unless a caller supplies a narrower
    # checkpoint. Values are native unit-table slot indexes, not scenario
    # unitId values. A loaded battle's victory condition is decoded from the
    # native save and must cover every enemy present in that battle; carrying
    # a scenario-specific pair of unit slots here silently turns a round-limit
    # defeat into an apparent success.
    [int[]] $ObjectiveUnits = @(),
    # Some native victory conditions prove a positional objective instead of
    # defeating a unit. These are native unit-table slots recovered from the
    # scenario command stream, not UI names. Supplying one requires both.
    [ValidateRange(-1, 0x72)]
    [int] $AdjacentObjectiveActorUnit = -1,
    [ValidateRange(-1, 0x72)]
    [int] $AdjacentObjectiveTargetUnit = -1,
    [switch] $NoPersistentControlHost,
    [string] $EvidenceOutput
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
Import-Module (Join-Path $PSScriptRoot 'runtime-trace-evidence.psm1')
$executablePath = (Resolve-Path -LiteralPath $Executable).Path
$imagePath = (Resolve-Path -LiteralPath $Image).Path
$sourceNativeDirectoryPath = (Resolve-Path -LiteralPath $NativeDirectory).Path
$nativeDirectoryPath = $sourceNativeDirectoryPath
$workingDirectoryPath = $root
$sandboxRoot = $null
$backgroundLauncher = Join-Path $PSScriptRoot 'run-desktop-background.ps1'
$windowAudit = Join-Path $PSScriptRoot 'audit-hidden-windows.ps1'
$controlInvoker = Join-Path $PSScriptRoot 'invoke-hidden-desktop-control.ps1'
$audioMuter = Join-Path $PSScriptRoot 'mute-process-audio.ps1'
$acceptanceStartedAt = Get-Date
$failureEvidenceWritten = $false
$script:acceptancePhaseClock = [Diagnostics.Stopwatch]::StartNew()
$script:acceptancePhaseSeconds = [ordered] @{}
$controlHostProcessId = 0
$controlHostLauncher = $null
$controlHostReadyFile = ''
$previousControlPipeEnvironment = $env:CAOCAO_CONTROL_PIPE
$previousControlHostPidEnvironment = $env:CAOCAO_CONTROL_HOST_PID

if (-not ('CaoCaoAcceptanceMemory' -as [type])) {
    $definition = @'
using System;
using System.Runtime.InteropServices;

public static class CaoCaoAcceptanceMemory {
    [DllImport(__KERNEL32__, SetLastError = true)]
    public static extern IntPtr OpenProcess(
        uint desiredAccess, bool inheritHandle, int processId);

    [DllImport(__KERNEL32__, SetLastError = true)]
    public static extern bool ReadProcessMemory(
        IntPtr process, IntPtr baseAddress, byte[] buffer,
        UIntPtr size, out UIntPtr bytesRead);

    [DllImport(__KERNEL32__)]
    public static extern bool CloseHandle(IntPtr handle);
}
'@
    $kernel32 = [string] [char] 34 + 'kernel32.dll' + [string] [char] 34
    $definition = $definition.Replace('__KERNEL32__', $kernel32)
    Add-Type -TypeDefinition $definition
}

if (-not ('CaoCaoAcceptanceResources' -as [type])) {
    $resourceDefinition = @'
using System;
using System.IO;
using System.Text;

public static class CaoCaoAcceptanceResources {
    private sealed class BitReader {
        private readonly byte[] data;
        private int position;
        private readonly int end;
        private int cache;
        private int count;

        public BitReader(byte[] source, int offset, int length) {
            data = source;
            position = offset;
            end = offset + length;
        }

        public int ReadBit() {
            if (count == 0) {
                if (position >= end) return -1;
                cache = data[position++];
                count = 8;
            }
            --count;
            int value = (cache & 0x80) != 0 ? 1 : 0;
            cache = (cache << 1) & 0xFF;
            return value;
        }

        public int ReadBits(int bits) {
            int value = 0;
            for (int i = 0; i < bits; ++i) {
                int bit = ReadBit();
                if (bit < 0) return -1;
                value = (value << 1) | bit;
            }
            return value;
        }

        public int ReadCode() {
            int value = 0;
            int bits = 0;
            while (true) {
                int bit = ReadBit();
                if (bit < 0) return -1;
                value = (value << 1) | bit;
                ++bits;
                if ((value & 1) == 0) break;
            }
            int remainder = ReadBits(bits);
            if (remainder < 0) return -1;
            return value + remainder;
        }
    }

    private static uint ReadBigEndian32(byte[] data, int offset) {
        return ((uint) data[offset] << 24) |
               ((uint) data[offset + 1] << 16) |
               ((uint) data[offset + 2] << 8) |
               (uint) data[offset + 3];
    }

    private static byte[] DecodeEntryZero(byte[] archive) {
        uint compressedSize = ReadBigEndian32(archive, 0x110);
        uint outputSize = ReadBigEndian32(archive, 0x114);
        uint payloadOffset = ReadBigEndian32(archive, 0x118);
        byte[] output = new byte[(int) outputSize];
        if (compressedSize == outputSize) {
            Buffer.BlockCopy(archive, (int) payloadOffset, output, 0,
                             (int) outputSize);
            return output;
        }
        BitReader reader = new BitReader(archive, (int) payloadOffset,
                                         (int) compressedSize);
        int destination = 0;
        while (destination < output.Length) {
            int code = reader.ReadCode();
            if (code < 0) break;
            if (code < 0x100) {
                output[destination++] = archive[0x10 + code];
            } else {
                int distance = code - 0x100;
                int lengthCode = reader.ReadCode();
                if (lengthCode < 0 || distance <= 0 || distance > destination)
                    break;
                int length = lengthCode + 3;
                for (int i = 0; i < length && destination < output.Length; ++i) {
                    output[destination] = output[destination - distance];
                    ++destination;
                }
            }
        }
        return output;
    }

    public static string[] ReadCharacterNames(string dataPath) {
        byte[] archive = File.ReadAllBytes(dataPath);
        byte[] table = DecodeEntryZero(archive);
        Encoding encoding = Encoding.GetEncoding(936);
        int count = table.Length / 0x20;
        string[] names = new string[count];
        for (int index = 0; index < count; ++index) {
            int offset = index * 0x20;
            int length = 0;
            while (length < 0x20 && table[offset + length] != 0) ++length;
            if (length > 0)
                names[index] = encoding.GetString(table, offset, length);
            else
                names[index] = String.Empty;
        }
        return names;
    }

    public static string ReadVictoryTarget(string savePath) {
        if (!File.Exists(savePath)) return String.Empty;
        Encoding encoding = Encoding.GetEncoding(936);
        string text = encoding.GetString(File.ReadAllBytes(savePath));
        int victory = text.IndexOf("胜利条件", StringComparison.Ordinal);
        if (victory < 0) return String.Empty;
        int failure = text.IndexOf("失败条件", victory + 4,
                                   StringComparison.Ordinal);
        string section = failure > victory
            ? text.Substring(victory, failure - victory)
            : text.Substring(victory);
        string[] verbs = new string[] { "打败", "击败", "击退", "打倒", "消灭" };
        foreach (string verb in verbs) {
            int start = section.IndexOf(verb, StringComparison.Ordinal);
            if (start < 0) continue;
            start += verb.Length;
            int end = start;
            while (end < section.Length) {
                char value = section[end];
                if (value == '\r' || value == '\n' || value == '。' ||
                    value == '，' || value == ',' || value == '；' ||
                    value == ';') break;
                ++end;
            }
            string target = section.Substring(start, end - start).Trim();
            if (target.Length > 0) return target;
        }
        return String.Empty;
    }
}
'@
    Add-Type -TypeDefinition $resourceDefinition
}

function Complete-AcceptancePhase {
    param([Parameter(Mandatory = $true)] [string] $Name)
    if ($null -eq $script:acceptancePhaseClock) { return }
    $script:acceptancePhaseClock.Stop()
    $script:acceptancePhaseSeconds[$Name] = [Math]::Round(
        $script:acceptancePhaseClock.Elapsed.TotalSeconds, 3)
    $script:acceptancePhaseClock.Restart()
}

function Start-HiddenControlHost {
    param([Parameter(Mandatory = $true)] [string] $DesktopName)

    $logDirectory = Join-Path $root 'build-win32\background-logs'
    [void] [IO.Directory]::CreateDirectory($logDirectory)
    $token = [guid]::NewGuid().ToString('N')
    $pipeName = 'CaoCaoControl-' + $token
    $script:controlHostReadyFile = Join-Path $logDirectory (
        $token + '.control-host-ready.json')
    $hostStdout = Join-Path $logDirectory ($token + '.control-host.stdout.log')
    $hostStderr = Join-Path $logDirectory ($token + '.control-host.stderr.log')
    $hostScript = Join-Path $PSScriptRoot 'hidden-desktop-control-host.ps1'
    $hostArguments = @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', $hostScript,
        '-PipeName', $pipeName,
        '-ReadyFile', $script:controlHostReadyFile,
        '-ControlScript', $controlInvoker
    )
    $encodedHostArguments = @($hostArguments | ForEach-Object {
        [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($_))
    }) -join '|'
    $powershell = Join-Path $PSHOME 'powershell.exe'
    $launcherArguments = @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', (Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'),
        '-Executable', $powershell,
        '-ArgumentsBase64', $encodedHostArguments,
        '-WorkingDirectory', $PSScriptRoot,
        '-DesktopName', $DesktopName
    )
    $script:controlHostLauncher = Start-Process `
        -FilePath $powershell `
        -ArgumentList $launcherArguments `
        -WorkingDirectory $PSScriptRoot `
        -WindowStyle Hidden `
        -PassThru `
        -RedirectStandardOutput $hostStdout `
        -RedirectStandardError $hostStderr
    $readyDeadline = (Get-Date).AddSeconds(15)
    while (-not (Test-Path -LiteralPath $script:controlHostReadyFile)) {
        if ($script:controlHostLauncher.HasExited) {
            $errorText = Get-Content -LiteralPath $hostStderr `
                -Raw -ErrorAction SilentlyContinue
            throw 'persistent hidden-desktop control host failed: ' + $errorText
        }
        if ((Get-Date) -ge $readyDeadline) {
            throw 'persistent hidden-desktop control host did not become ready'
        }
        Start-Sleep -Milliseconds 25
    }
    $ready = Get-Content -LiteralPath $script:controlHostReadyFile -Raw |
        ConvertFrom-Json
    $script:controlHostProcessId = [int] $ready.processId
    if (-not (Get-Process -Id $script:controlHostProcessId `
            -ErrorAction SilentlyContinue)) {
        throw 'persistent hidden-desktop control host exited after becoming ready'
    }
    $env:CAOCAO_CONTROL_PIPE = $pipeName
    $env:CAOCAO_CONTROL_HOST_PID = [string] $script:controlHostProcessId
    Write-Output (('runtime checkpoint: persistent hidden-desktop control ' +
        'ready (process={0})') -f $script:controlHostProcessId)
}

function Write-AcceptanceEvidence {
    param(
        [string] $EvidencePath,
        [System.Collections.IDictionary] $EvidenceDocument
    )
    if ([string]::IsNullOrWhiteSpace($EvidencePath)) { return $null }
    $fullPath = if ([IO.Path]::IsPathRooted($EvidencePath)) {
        $EvidencePath
    } else {
        Join-Path $root $EvidencePath
    }
    $directory = Split-Path -Parent $fullPath
    if (-not [string]::IsNullOrWhiteSpace($directory)) {
        [void] [IO.Directory]::CreateDirectory($directory)
    }
    [IO.File]::WriteAllText(
        $fullPath,
        ($EvidenceDocument | ConvertTo-Json -Depth 8) +
            [Environment]::NewLine,
        [Text.UTF8Encoding]::new($false))
    return $fullPath
}

function Get-ReadableFileSha256 {
    param([string] $Path)
    if ([string]::IsNullOrWhiteSpace($Path) -or
            -not (Test-Path -LiteralPath $Path)) {
        return ''
    }
    try {
        $stream = [IO.File]::Open(
            $Path, [IO.FileMode]::Open, [IO.FileAccess]::Read,
            [IO.FileShare]::ReadWrite)
        try {
            $hasher = [Security.Cryptography.SHA256]::Create()
            try {
                $hash = $hasher.ComputeHash($stream)
                return (-join ($hash | ForEach-Object { $_.ToString('x2') }))
            } finally {
                $hasher.Dispose()
            }
        } finally {
            $stream.Dispose()
        }
    } catch {
        return ''
    }
}

if ($CaptureBattleCheckpointOnly) {
    $CaptureBattleCheckpoint = $true
    $ExercisePlaythrough = $true
}

if ($CaptureVictoryEdgeCheckpointOnly) {
    if (-not $ExerciseLoadedBattle) {
        $ExercisePlaythrough = $true
    }
}

if ($ExercisePlaythrough) {
    $ExerciseStory = $true
    $ExerciseStoryChoice = $true
}

if ($ExerciseLoadedBattle) {
    $ExerciseLoadGame = $true
}

if ($LoadedBattleMovementCancelOnly) {
    $LoadedBattleUnitActionOnly = $true
}
if ($LoadedBattleAttackOnly) {
    $ExerciseLoadedBattle = $true
    $ExerciseLoadGame = $true
}
if ($LoadedBattleVictoryBoundaryOnly) {
    $ExerciseLoadedBattle = $true
    $ExerciseLoadGame = $true
}
if ($CaptureLoadedAttackCheckpoint) {
    $LoadedBattleAttackOnly = $true
    $ExerciseLoadedBattle = $true
    $ExerciseLoadGame = $true
}
if ($LoadedBattleEnemyRoundOverlapOnly) {
    $ExerciseLoadedBattle = $true
    $ExerciseLoadGame = $true
}
if ($LoadedBattleUnitActionOnly) {
    $ExerciseLoadedBattle = $true
    $ExerciseLoadGame = $true
}

if ($LoadedBattleReadyOnly -and -not $ExerciseLoadedBattle) {
    throw 'LoadedBattleReadyOnly requires ExerciseLoadedBattle'
}
if ($LoadedCheckpointOnly -and -not $ExerciseLoadedBattle) {
    throw 'LoadedCheckpointOnly requires ExerciseLoadedBattle'
}
if (-not [string]::IsNullOrWhiteSpace($ExpectedLoadedCommandPrefix) -and
        -not $LoadedCheckpointOnly) {
    throw 'ExpectedLoadedCommandPrefix requires LoadedCheckpointOnly'
}
if ($LoadedCheckpointOnly -and $LoadedBattleReadyOnly) {
    throw 'LoadedCheckpointOnly and LoadedBattleReadyOnly are separate gates'
}
if ($LoadedBattleUnitActionOnly -and (
        $LoadedCheckpointOnly -or $LoadedBattleReadyOnly -or
        $LoadedBattleAttackOnly)) {
    throw 'LoadedBattleUnitActionOnly is a separate loaded-battle gate'
}
if ($LoadedBattleAttackOnly -and (
        $LoadedCheckpointOnly -or $LoadedBattleReadyOnly)) {
    throw 'LoadedBattleAttackOnly is a separate loaded-battle gate'
}
if ($LoadedBattleVictoryBoundaryOnly -and (
        $LoadedCheckpointOnly -or $LoadedBattleReadyOnly -or
        $LoadedBattleUnitActionOnly -or $LoadedBattleAttackOnly -or
        $CaptureLoadedAttackCheckpoint -or
        $LoadedBattleEnemyRoundOverlapOnly -or
        $LoadedBattleEnemyRoundSweep)) {
    throw 'LoadedBattleVictoryBoundaryOnly is a separate loaded-battle gate'
}
if ($LoadedBattleEnemyRoundOverlapOnly -and (
        $LoadedBattleUnitActionOnly -or $LoadedCheckpointOnly -or
        $LoadedBattleReadyOnly -or $LoadedBattleAttackOnly)) {
    throw 'LoadedBattleEnemyRoundOverlapOnly is a separate loaded-battle gate'
}
if ($LoadedBattleEnemyRoundSweep -and -not $LoadedBattleEnemyRoundOverlapOnly) {
    throw 'LoadedBattleEnemyRoundSweep requires LoadedBattleEnemyRoundOverlapOnly'
}

if ($ExerciseStoryChoice -and -not $ExerciseStory) {
    throw 'ExerciseStoryChoice requires ExerciseStory'
}
if ($ExerciseUnitAction -and -not $ExerciseStory) {
    throw 'ExerciseUnitAction requires ExerciseStory'
}
if ($ExerciseMovement -and -not $ExerciseUnitAction) {
    throw 'ExerciseMovement requires ExerciseUnitAction'
}
if ($ExerciseMovementCancel -and -not $ExerciseMovement) {
    throw 'ExerciseMovementCancel requires ExerciseMovement'
}
if ($ExerciseAttack -and -not $ExerciseUnitAction) {
    throw 'ExerciseAttack requires ExerciseUnitAction'
}
if ($ExerciseAttack -and $ExerciseMovement) {
    throw 'ExerciseAttack and ExerciseMovement are separate acceptance gates'
}
if ($ExercisePlaythrough -and (
        $ExerciseAttack -or $ExerciseMovement -or $ExerciseMovementCancel -or
        $ExerciseEnvironmentDialog -or $ExerciseLoadProgressDialog -or
        $ExerciseLoadGame -or $ExerciseSaveGame -or
        $ExerciseInformationMenus -or $ExerciseApplicationMenuExtensions)) {
    throw 'ExercisePlaythrough is a separate full-stage acceptance gate'
}
if (($AdjacentObjectiveActorUnit -lt 0) -ne
        ($AdjacentObjectiveTargetUnit -lt 0)) {
    throw ('AdjacentObjectiveActorUnit and AdjacentObjectiveTargetUnit ' +
        'must be supplied together')
}
if ($AdjacentObjectiveActorUnit -ge 0 -and
        $AdjacentObjectiveActorUnit -eq $AdjacentObjectiveTargetUnit) {
    throw 'adjacent objective actor and target must be different units'
}
if ($CaptureBattleCheckpoint -and -not (
        $ExercisePlaythrough -or $ExerciseLoadedBattle)) {
    throw 'CaptureBattleCheckpoint requires a battle playthrough gate'
}
if ($CaptureBattleCheckpointOnly -and $ExerciseLoadedBattle) {
    throw 'CaptureBattleCheckpointOnly is a new-game checkpoint gate'
}
if ($CaptureEnemyMovementCheckpoint -and -not (
        $ExercisePlaythrough -or $ExerciseLoadedBattle)) {
    throw 'CaptureEnemyMovementCheckpoint requires a battle playthrough gate'
}
if ($CaptureEnemyMovementCheckpointOnly -and
        -not $CaptureEnemyMovementCheckpoint) {
    throw ('CaptureEnemyMovementCheckpointOnly requires ' +
        'CaptureEnemyMovementCheckpoint')
}
if ($CapturePlaythroughCheckpointOnly -and
        $CapturePlaythroughCheckpointAtRound -le 0) {
    throw ('CapturePlaythroughCheckpointOnly requires a positive ' +
        'CapturePlaythroughCheckpointAtRound')
}
if ($CapturePlaythroughCheckpointAtRound -gt 0 -and -not (
        $ExercisePlaythrough -or $ExerciseLoadedBattle)) {
    throw ('CapturePlaythroughCheckpointAtRound requires a battle ' +
        'playthrough gate')
}
if ($CapturePlaythroughCheckpointOnly -and (
        $CaptureBattleCheckpointOnly -or
        $CaptureEnemyMovementCheckpointOnly -or
        $CaptureLoadedAttackCheckpoint -or $LoadedBattleAttackOnly)) {
    throw 'CapturePlaythroughCheckpointOnly is a separate checkpoint gate'
}
if ($CaptureVictoryEdgeCheckpointOnly -and (
        $CapturePlaythroughCheckpointOnly -or
        $CaptureBattleCheckpointOnly -or
        $CaptureEnemyMovementCheckpointOnly -or
        $CaptureLoadedAttackCheckpoint -or $LoadedBattleAttackOnly -or
        ($ExerciseLoadedBattle -and $ExercisePlaythrough))) {
    throw 'CaptureVictoryEdgeCheckpointOnly is a separate checkpoint gate'
}
if ($CaptureVictoryEdgeCheckpointHPThreshold -gt 0 -and
        -not $CaptureVictoryEdgeCheckpointOnly) {
    throw ('CaptureVictoryEdgeCheckpointHPThreshold requires ' +
        'CaptureVictoryEdgeCheckpointOnly')
}
if ($ExerciseLoadedBattle -and (
        $ExerciseStory -or $ExerciseUnitAction -or $ExerciseAttack -or
        $ExerciseMovement -or $ExerciseMovementCancel -or
        $ExercisePlaythrough -or $ExerciseEnvironmentDialog -or
        $ExerciseLoadProgressDialog -or $ExerciseInformationMenus -or
        $ExerciseApplicationMenuExtensions)) {
    throw 'ExerciseLoadedBattle is a separate full-stage acceptance gate'
}
if ($ExerciseSaveGame -and -not $ExerciseLoadGame) {
    throw 'ExerciseSaveGame requires ExerciseLoadGame'
}
if ($ExerciseInformationMenus -and -not $ExerciseLoadGame) {
    throw 'ExerciseInformationMenus requires ExerciseLoadGame'
}
if ($ExerciseApplicationMenuExtensions -and (
        $ExerciseStory -or $ExerciseUnitAction -or $ExerciseAttack -or
        $ExerciseMovement -or $ExerciseEnvironmentDialog -or
        $ExerciseLoadProgressDialog -or $ExerciseLoadGame)) {
    throw 'ExerciseApplicationMenuExtensions is a separate title-menu acceptance gate'
}
# Every runtime gate may write saves or mutable configuration. Keep the
# caller-supplied native directory immutable; the sandbox hard-links immutable
# resources and copies only files that the game can modify.
$sandboxCreator = Join-Path $PSScriptRoot 'new-runtime-sandbox.ps1'
$sandboxBase = Join-Path $root 'build-win32\runtime-sandboxes'
[void] (New-Item -ItemType Directory -Path $sandboxBase -Force)
$sandboxRoot = Join-Path $sandboxBase ([guid]::NewGuid().ToString('N'))
$sandbox = & $sandboxCreator `
    -SourceDirectory $sourceNativeDirectoryPath `
    -DestinationRoot $sandboxRoot
$nativeDirectoryPath = $sandbox.NativeDirectory
$workingDirectoryPath = $sandbox.WorkingDirectory
$musicHelperPath = Join-Path $nativeDirectoryPath 'Mp3SERV.DAT'

function Get-MusicHelperProcesses {
    $expected = [IO.Path]::GetFullPath($musicHelperPath)
    foreach ($process in @(Get-Process -Name 'Mp3SERV' `
            -ErrorAction SilentlyContinue)) {
        try {
            if ([IO.Path]::GetFullPath($process.Path) -eq $expected) {
                $process
            }
        } catch {
            # A process owned by another user cannot expose its path. It also
            # cannot have been launched by this sandbox as the current user.
        }
    }
}
if ($ExerciseLoadGame -and (
        $ExerciseStory -or $ExerciseUnitAction -or $ExerciseAttack -or
        $ExerciseMovement -or $ExerciseEnvironmentDialog -or
        $ExerciseLoadProgressDialog)) {
    throw 'ExerciseLoadGame is a separate title-menu acceptance gate'
}

$gameProcessId = 0
$gameProcess = $null
$audioWatcherProcessId = 0
$desktopName = $null
$environmentDialogExercised = $false
$environmentStateApplied = $false
$environmentStateRestored = $false
$loadProgressDialogExercised = $false
$loadGameExercised = $false
$saveGameExercised = $false
$informationMenusExercised = 0
$informationMenuEvidence = $null
$applicationMenuExtensionsExercised = $false
$applicationMenuExtensionEvidence = $null
$playthroughEvidence = $null
$battleCheckpointEvidence = $null
$loadedAttackCheckpointEvidence = $null
$loadedAttackCheckpointCaptured = $false
$victoryEdgeCheckpointEvidence = $null
$victoryEdgeCheckpointCaptured = $false
$victoryEdgeCheckpointPending = $false
$victoryEdgeStableSince = $null
$victoryEdgeCheckpointSaveCount = 0
$victoryEdgeCheckpointSavedProgress = ''
$victoryEdgeCheckpointSavedAt = $null
$victoryEdgeCheckpointDiagnostic = ''
$enemyMovementCheckpointEvidence = $null
$enemyMovementCheckpointCaptured = $false
$loadedCheckpointEvidence = $null
$battleCheckpointCaptureOnlyCompleted = $false
$script:playthroughDialogInterrupted = $false

function Convert-ExpectedSequencePrefix {
    param([Parameter(Mandatory = $true)] [string] $Value)
    $commands = [Collections.Generic.List[int]]::new()
    foreach ($field in ($Value -split ',')) {
        $token = $field.Trim()
        if ($token.Length -eq 0) {
            throw 'ExpectedLoadedCommandPrefix contains an empty command'
        }
        $command = 0
        if (-not [int]::TryParse(
                $token,
                [Globalization.NumberStyles]::None,
                [Globalization.CultureInfo]::InvariantCulture,
                [ref] $command) -or $command -lt 0 -or $command -gt 255) {
            throw ("invalid sequence command '{0}'" -f $token)
        }
        $commands.Add($command)
    }
    if ($commands.Count -eq 0) {
        throw 'ExpectedLoadedCommandPrefix must contain at least one command'
    }
    return [int[]] $commands.ToArray()
}

function Get-LoadedSequenceCommandPrefix {
    param([Parameter(Mandatory = $true)] [string] $TraceText)
    $resetIndex = $TraceText.LastIndexOf(
        'sequence-entry-count count=',
        [StringComparison]::Ordinal)
    if ($resetIndex -lt 0) { return [int[]] @() }
    $commands = [Collections.Generic.List[int]]::new()
    foreach ($match in [regex]::Matches(
            $TraceText.Substring($resetIndex),
            '(?m)^sequence-command code=(?<command>[0-9a-fA-F]+)')) {
        $commands.Add([Convert]::ToInt32(
            $match.Groups['command'].Value, 16))
        if ($commands.Count -ge 32) { break }
    }
    return [int[]] $commands.ToArray()
}

function Test-LoadedSequenceCommandPrefix {
    param(
        [Parameter(Mandatory = $true)]
        [AllowNull()]
        [int[]] $Actual,
        [Parameter(Mandatory = $true)] [int[]] $Expected
    )
    if ($null -eq $Actual -or $Actual.Count -lt $Expected.Count) {
        return $false
    }
    for ($index = 0; $index -lt $Expected.Count; ++$index) {
        if ($Actual[$index] -ne $Expected[$index]) { return $false }
    }
    return $true
}

$expectedLoadedCommands = if (
        [string]::IsNullOrWhiteSpace($ExpectedLoadedCommandPrefix)) {
    [int[]] @()
} else {
    Convert-ExpectedSequencePrefix $ExpectedLoadedCommandPrefix
}

function Get-GameExitCode {
    if ($null -eq $gameProcess) { return $null }
    $gameProcess.Refresh()
    if ($gameProcess.HasExited) { return $gameProcess.ExitCode }
    return $null
}

function Get-GameWindows {
    if ($gameProcessId -eq 0) { return '' }
    if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
        return ''
    }
    return (& $windowAudit -ProcessId $gameProcessId `
        -DesktopPrefix $desktopName | Out-String)
}

function Get-VisibleNativeDialogHandleForControl {
    param(
        [Parameter(Mandatory = $true)]
        [string] $Windows,
        [Parameter(Mandatory = $true)]
        [int] $ControlId
    )
    [UInt64] $dialogHandle = 0
    foreach ($line in ($Windows -split '\r?\n')) {
        $windowMatch = [regex]::Match(
            $line,
            '^window=(?<handle>\d+) class=#32770 .* visible=True')
        if ($windowMatch.Success) {
            $dialogHandle = [UInt64] $windowMatch.Groups['handle'].Value
            continue
        }
        if ($line -match '^window=') {
            $dialogHandle = 0
            continue
        }
        if ($dialogHandle -eq 0) { continue }
        $controlPattern = (
            '^\s+child=\d+ id={0} class=[^ ]+ .* visible=True' -f
            $ControlId)
        if ($line -match $controlPattern) {
            return $dialogHandle
        }
    }
    return [UInt64] 0
}

function Get-VisibleUnitInformationDialogHandle {
    param([Parameter(Mandatory = $true)] [string] $Windows)
    foreach ($line in ($Windows -split '\r?\n')) {
        $windowMatch = [regex]::Match(
            $line,
            '^window=(?<handle>\d+) class=#32770 title=武将情报 .* visible=True')
        if ($windowMatch.Success) {
            return [UInt64] $windowMatch.Groups['handle'].Value
        }
    }
    return [UInt64] 0
}

function Close-UnexpectedUnitInformationDialog {
    param([Parameter(Mandatory = $true)] [string] $Windows)
    $dialogHandle = Get-VisibleUnitInformationDialogHandle `
        -Windows $Windows
    if ($dialogHandle -eq 0) { return $false }
    $closeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 2 `
        -WindowMatchControlId 1027 `
        -WindowHandle $dialogHandle `
        -Message 0x00F5 `
        -Activate)
    if (-not ($closeLines | Where-Object { $_ -eq 'sent' })) {
        throw ('unit information dialog dismissal failed: ' +
            ($closeLines -join '; '))
    }
    # WM_COMMAND is posted. The caller often needs to drive the action menu
    # immediately after this modal disappears, so do not report success until
    # the native window has actually gone away.
    $closeDeadline = (Get-Date).AddSeconds(2)
    do {
        Start-Sleep -Milliseconds 25
        if ((Get-VisibleUnitInformationDialogHandle `
                -Windows (Get-GameWindows)) -eq 0) {
            return $true
        }
    } while ((Get-Date) -lt $closeDeadline)
    return $true
}

function Get-VisibleNativeGameClientSize {
    param(
        [Parameter(Mandatory = $true)]
        [string] $Windows
    )
    $clientWidth = 0
    $clientHeight = 0
    foreach ($line in ($Windows -split '\r?\n')) {
        $windowMatch = [regex]::Match(
            $line,
            '^window=\d+ class=[^ ]+ .* visible=True .* ' +
            'client=(?<width>\d+)x(?<height>\d+) ')
        if ($windowMatch.Success) {
            $clientWidth = [int] $windowMatch.Groups['width'].Value
            $clientHeight = [int] $windowMatch.Groups['height'].Value
            continue
        }
        if ($line -match '^window=') {
            $clientWidth = 0
            $clientHeight = 0
            continue
        }
        if ($clientWidth -gt 0 -and
                $line -match '^\s+child=\d+ id=113 class=ToolbarWindow32 ' +
                    '.* visible=True') {
            return [pscustomobject] @{
                Width = $clientWidth
                Height = $clientHeight
            }
        }
    }
    return $null
}

function Wait-ForGameState {
    param(
        [Parameter(Mandatory = $true)]
        [scriptblock] $Predicate,
        [Parameter(Mandatory = $true)]
        [string] $Description,
        [ValidateRange(0, 300)]
        [int] $WaitSeconds = 0
    )
    $effectiveTimeout = if ($WaitSeconds -gt 0) {
        $WaitSeconds
    } else {
        $TimeoutSeconds
    }
    $deadline = (Get-Date).AddSeconds($effectiveTimeout)
    do {
        if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
            throw "game exited while waiting for $Description"
        }
        $windows = Get-GameWindows
        if (& $Predicate $windows) { return $windows }
        Start-Sleep -Milliseconds 250
    } while ((Get-Date) -lt $deadline)
    Write-Host '--- WINDOWS ON WAIT TIMEOUT ---'
    Get-GameWindows | Out-Host
    Get-GameWindows | Set-Content -LiteralPath `
        (Join-Path $root 'build-win32\wait-timeout-audit.log') -Encoding UTF8
    throw "timed out waiting for $Description"
}

function Wait-ForLoadedCheckpoint {
    param(
        [Parameter(Mandatory = $true)]
        [scriptblock] $Predicate,
        [Parameter(Mandatory = $true)]
        [string] $Description
    )
    $startedAt = Get-Date
    $dialogEndedAt = $null
    $deadline = $startedAt.AddSeconds($LoadedCheckpointWaitSeconds)
    do {
        if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
            throw 'game exited while waiting for the loaded checkpoint'
        }
        $windows = Get-GameWindows
        if (& $Predicate $windows) { return $windows }

        $trace = Get-RuntimeTraceText
        $resetReached = $trace -match
            'sequence-fields-reset entry=\d+ cursor=\d+'
        $startupReached = $trace -match
            'startup-interaction mode=\d+ entry=0 cursor=0'
        if ($resetReached -or $startupReached) {
            $shortDeadline = (Get-Date).AddSeconds(3)
            if ($shortDeadline -lt $deadline) { $deadline = $shortDeadline }
        } elseif ($trace -match 'save-stream-results ' -and
                $trace -match 'readable-dialog-box end result=00000009') {
            if ($null -eq $dialogEndedAt) {
                $dialogEndedAt = Get-Date
            } elseif (((Get-Date) - $dialogEndedAt).TotalSeconds -ge 1.0) {
                $loadState = [regex]::Match(
                    $trace,
                    '(?m)^load-state-bytes=.*$').Value
                throw ('first divergence after native load confirmation: ' +
                    'save stream completed and the load dialog ended, but ' +
                    'neither 0x0041023C nor startup interaction resumed ' +
                    [Environment]::NewLine + $loadState)
            }
        }
        Start-Sleep -Milliseconds 100
    } while ((Get-Date) -lt $deadline)

    Write-Host '--- TRACE TAIL ON LOAD CHECKPOINT TIMEOUT ---'
    $traceTail = Get-RuntimeTraceText
    if ($traceTail.Length -gt 8192) {
        $traceTail = $traceTail.Substring($traceTail.Length - 8192)
    }
    Write-Host $traceTail
    Get-GameWindows | Out-Host
    throw ('timed out waiting for ' + $Description)
}

function Invoke-NativeCommandDialog {
    param(
        [Parameter(Mandatory = $true)]
        [uint32] $Command,
        [Parameter(Mandatory = $true)]
        [string] $DialogTitle,
        [Parameter(Mandatory = $true)]
        [int] $CloseControlId,
        [string] $RequiredPattern = '',
        [Parameter(Mandatory = $true)]
        [string] $Description
    )
    $commandLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 0 `
        -WindowMatchControlId 113 `
        -Message 0x0111 `
        -WParam $Command `
        -Post)
    if (-not ($commandLines | Where-Object { $_ -eq 'sent' })) {
        throw ($Description + ' command failed: ' + ($commandLines -join '; '))
    }
    $titlePattern = 'class=#32770 title=' +
        [regex]::Escape($DialogTitle) + ' .*visible=True'
    $dialogWindows = Wait-ForGameState {
        param($windows)
        ($windows -match $titlePattern) -and
            ([string]::IsNullOrEmpty($RequiredPattern) -or
             ($windows -match $RequiredPattern))
    } $Description
    $closeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId $CloseControlId `
        -Message 0x00F5)
    if (-not ($closeLines | Where-Object { $_ -match '^\d+$' })) {
        throw ($Description + ' did not close: ' + ($closeLines -join '; '))
    }
    [void] (Wait-ForGameState {
        param($windows)
        ($windows -notmatch $titlePattern) -and
            ($windows -match 'id=113 class=ToolbarWindow32 .* visible=True')
    } ('the stage after closing ' + $Description))
    Write-Output ('runtime checkpoint: ' + $Description +
        ' opened and the stage restored')
    return $dialogWindows
}

try {
    $launchLines = & $backgroundLauncher `
        -Executable $executablePath `
        -WorkingDirectory $workingDirectoryPath `
        $imagePath `
        --native-dir $nativeDirectoryPath `
        --start `
        --reject-native-code `
        --trace
    $gameProcessId = [int] ($launchLines |
        Where-Object { $_ -match '^\d+$' } |
        Select-Object -First 1)
    $gameProcess = [System.Diagnostics.Process]::GetProcessById($gameProcessId)
    $desktopName = $launchLines |
        Where-Object { $_ -match '^Desktop name: (.+)$' } |
        Select-Object -First 1 |
        ForEach-Object { $Matches[1] }
    $audioWatcherProcessId = [int] ($launchLines |
        Where-Object { $_ -match '^Audio watcher PID: (\d+)$' } |
        Select-Object -First 1 |
        ForEach-Object { $Matches[1] })
    if ($gameProcessId -le 0 -or [string]::IsNullOrEmpty($desktopName)) {
        throw 'background launcher did not return a game process and desktop'
    }
    if (-not $NoPersistentControlHost) {
        Start-HiddenControlHost -DesktopName $desktopName
    }

    $commandLine = (Get-CimInstance Win32_Process |
        Where-Object { $_.ProcessId -eq $gameProcessId } |
        Select-Object -ExpandProperty CommandLine -ErrorAction Stop)
    if ($commandLine -notmatch '(?:^|\s)--mute(?:\s|$)') {
        throw 'background game was not launched with --mute'
    }
    if ($commandLine -notmatch '(?:^|\s)--reject-native-code(?:\s|$)') {
        throw 'background game did not enable code-only enforcement'
    }
    Complete-AcceptancePhase -Name 'launch'

    $runtimeTraceLog = Get-ChildItem `
        -LiteralPath (Join-Path $root 'build-win32\background-logs') `
        -Filter '*.audio-mute-pid.txt' |
        Where-Object {
            (Get-Content -LiteralPath $_.FullName -Raw -ErrorAction SilentlyContinue).Trim() -eq
                [string] $gameProcessId
        } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($null -eq $runtimeTraceLog) {
        throw 'cannot locate the runtime trace for the launched game'
    }
    $traceToken = $runtimeTraceLog.Name.Substring(
        0, $runtimeTraceLog.Name.IndexOf('.', [StringComparison]::Ordinal))
    $tracePath = Join-Path $runtimeTraceLog.DirectoryName `
        ($traceToken + '.hidden-stderr.log')

    $script:runtimeTraceCachePath = ''
    $script:runtimeTraceCacheOffset = [long] 0
    $script:runtimeTraceCacheText = ''
    $script:runtimeTraceTailCacheText = ''
    $script:runtimeTraceTailCacheMaximumLength = 0
    $script:runtimeTraceTailCacheSourceLength = -1
    $script:runtimeTraceCountCache = @{}

    function Get-RuntimeTraceText {
        if (-not (Test-Path -LiteralPath $tracePath)) { return '' }
        if ($script:runtimeTraceCachePath -ne $tracePath) {
            $script:runtimeTraceCachePath = $tracePath
            $script:runtimeTraceCacheOffset = [long] 0
            $script:runtimeTraceCacheText = ''
            $script:runtimeTraceTailCacheText = ''
            $script:runtimeTraceTailCacheMaximumLength = 0
            $script:runtimeTraceTailCacheSourceLength = -1
            $script:runtimeTraceCountCache = @{}
        }
        # The native process keeps stderr open for the whole run. Keep a
        # cumulative in-memory trace and read only appended bytes. Re-reading
        # the entire multi-megabyte file on every 100 ms poll made the
        # acceptance driver contend with the game it was measuring.
        for ($attempt = 0; $attempt -lt 5; $attempt++) {
            try {
                $length = (Get-Item -LiteralPath $tracePath).Length
                if ($length -lt $script:runtimeTraceCacheOffset) {
                    $script:runtimeTraceCacheOffset = [long] 0
                    $script:runtimeTraceCacheText = ''
                    $script:runtimeTraceTailCacheText = ''
                    $script:runtimeTraceTailCacheMaximumLength = 0
                    $script:runtimeTraceTailCacheSourceLength = -1
                    $script:runtimeTraceCountCache = @{}
                }
                if ([long] $length -eq $script:runtimeTraceCacheOffset) {
                    return [string] $script:runtimeTraceCacheText
                }
                $stream = [System.IO.File]::Open(
                    $tracePath,
                    [System.IO.FileMode]::Open,
                    [System.IO.FileAccess]::Read,
                    [System.IO.FileShare]::ReadWrite -bor
                        [System.IO.FileShare]::Delete)
                try {
                    $stream.Position = $script:runtimeTraceCacheOffset
                    $buffer = [byte[]]::new(262144)
                    $memory = [System.IO.MemoryStream]::new()
                    try {
                        while (($read = $stream.Read(
                                    $buffer, 0, $buffer.Length)) -gt 0) {
                            $memory.Write($buffer, 0, $read)
                        }
                        $newText = [System.Text.Encoding]::UTF8.GetString(
                            $memory.ToArray())
                    } finally {
                        $memory.Dispose()
                    }
                    $script:runtimeTraceCacheOffset = [long] $stream.Position
                } finally {
                    $stream.Dispose()
                }
                if ($script:runtimeTraceCacheText.Length -eq 0 -and
                        $newText.Length -gt 0 -and
                        $newText[0] -eq [char] 0xFEFF) {
                    $newText = $newText.Substring(1)
                }
                $script:runtimeTraceCacheText += $newText
                return [string] $script:runtimeTraceCacheText
            } catch [System.IO.IOException] {
                Start-Sleep -Milliseconds 20
            }
        }
        throw ('cannot read live runtime trace: ' + $tracePath)
    }

    function Get-RuntimeTraceTailText {
        param(
            [ValidateRange(1, 16777216)]
            [int] $MaximumLength = 1048576
        )
        $trace = [string] (Get-RuntimeTraceText)
        if ($trace.Length -le $MaximumLength) { return $trace }
        if ($script:runtimeTraceTailCacheSourceLength -eq $trace.Length -and
                $script:runtimeTraceTailCacheMaximumLength -eq $MaximumLength) {
            return [string] $script:runtimeTraceTailCacheText
        }
        $script:runtimeTraceTailCacheText = $trace.Substring(
            $trace.Length - $MaximumLength)
        $script:runtimeTraceTailCacheSourceLength = $trace.Length
        $script:runtimeTraceTailCacheMaximumLength = $MaximumLength
        return [string] $script:runtimeTraceTailCacheText
    }

    function Get-CumulativeTraceMatchCount {
        param(
            [AllowEmptyString()]
            [string] $TraceText,
            [Parameter(Mandatory = $true)]
            [string] $Pattern,
            [string] $Key = $Pattern
        )
        if ([string]::IsNullOrEmpty($TraceText)) { return 0 }

        $cacheKey = $tracePath + [char] 0 + $Key
        $entry = if ($script:runtimeTraceCountCache.ContainsKey($cacheKey)) {
            $script:runtimeTraceCountCache[$cacheKey]
        } else {
            $null
        }
        if ($null -eq $entry -or $TraceText.Length -lt $entry.Length) {
            $entry = [pscustomobject] @{
                Length = 0L
                Count = 0
            }
        }

        # Story and battle polls request the same counts several times per
        # frame. Count only newly appended text. The overlap catches patterns
        # split across an incremental read without rescanning the whole trace.
        $overlap = [Math]::Min(8192L, [long] $entry.Length)
        $start = [int] ([long] $entry.Length - $overlap)
        $window = $TraceText.Substring($start)
        $count = [int] $entry.Count
        foreach ($match in [regex]::Matches($window, $Pattern)) {
            $absoluteStart = [long] $start + $match.Index
            $absoluteEnd = $absoluteStart + $match.Length
            # A multi-line native record can begin in the overlap and finish
            # after the previous scan boundary. Count it once when its end
            # crosses that boundary, while ignoring matches wholly inside the
            # overlap that were already counted on an earlier poll.
            if ($absoluteStart -ge $entry.Length -or
                    ($absoluteStart -lt $entry.Length -and
                        $absoluteEnd -gt $entry.Length)) {
                ++$count
            }
        }
        $script:runtimeTraceCountCache[$cacheKey] = [pscustomobject] @{
            Length = [long] $TraceText.Length
            Count = $count
        }
        return [int] $count
    }

    function Get-OpenReadableDialogDescriptor {
        # A readable-dialog begin/end pair brackets the native DialogBoxParamA
        # call, including its blocking lifetime. The last unmatched begin is
        # therefore the modal that currently owns input. Classifying it by the
        # recovered resource id prevents file dialogs from being acknowledged
        # as ordinary story text.
        $tail = [string] (Get-RuntimeTraceTailText -MaximumLength 1048576)
        $begins = [regex]::Matches(
            $tail,
            ('(?m)^readable-dialog-box begin instance=(?<instance>\S+) ' +
                'template=(?<template>[0-9A-Fa-f]+) parent=(?<parent>\S+) ' +
                'procedure=(?<procedure>[0-9A-Fa-f]+) ' +
                'parameter=(?<parameter>-?\d+)\r?$'))
        if ($begins.Count -eq 0) { return $null }
        $lastBegin = $begins[$begins.Count - 1]
        $lastEndIndex = $tail.LastIndexOf(
            'readable-dialog-box end ', [StringComparison]::Ordinal)
        if ($lastEndIndex -gt $lastBegin.Index) { return $null }
        $dialogWindowMatch = [regex]::Match(
            $tail.Substring($lastBegin.Index),
            '(?m)^dialog-tracking message=0110 window=(?<window>[0-9A-Fa-f]+) ')
        return [pscustomobject] @{
            Instance = [Convert]::ToUInt64(
                $lastBegin.Groups['instance'].Value, 16)
            Window = if ($dialogWindowMatch.Success) {
                [Convert]::ToUInt64(
                    $dialogWindowMatch.Groups['window'].Value, 16)
            } else {
                [UInt64] 0
            }
            Template = [Convert]::ToInt32(
                $lastBegin.Groups['template'].Value, 16)
            Parent = $lastBegin.Groups['parent'].Value
            Procedure = $lastBegin.Groups['procedure'].Value
            Parameter = [long] $lastBegin.Groups['parameter'].Value
        }
    }

    function Invoke-OpenFixedConfirmation {
        param(
            [Parameter(Mandatory = $true)] $Descriptor
        )
        # Resource 0x0154 is the native fixed confirmation template. Its two
        # command controls are the PE-defined IDs 6 (confirm) and 7 (cancel).
        # The recovered wrapper 0x00474B0F treats only a DialogBoxParamA result
        # of exactly 6 as success, so tests must drive the real confirm control
        # instead of guessing a story-dialogue click point. A stale map/story
        # coordinate can leave this modal open indefinitely even though the
        # product branch is correct.
        if ([int] $Descriptor.Template -ne 0x0154) {
            throw ('fixed-confirmation helper received template {0:X4}' -f
                [int] $Descriptor.Template)
        }
        $dialogHandle = [UInt64] $Descriptor.Window
        $deadline = (Get-Date).AddSeconds(2)
        do {
            $confirmArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 6
                Message = 0x00F5
                Activate = $true
            }
            if ($dialogHandle -ne 0) {
                $confirmArguments.WindowHandle = $dialogHandle
            }
            $lines = @(& $controlInvoker @confirmArguments)
            if ($lines | Where-Object { [string] $_ -eq 'sent' }) {
                return $true
            }
            if ($dialogHandle -eq 0) {
                $dialogHandle = Get-VisibleNativeDialogHandleForControl `
                    -Windows (Get-GameWindows) -ControlId 6
            }
            Start-Sleep -Milliseconds 50
        } while ((Get-Date) -lt $deadline)
        throw ('native fixed confirmation button 6 did not accept input: ' +
            ($lines -join '; '))
    }

    function Invoke-OpenNativeSaveDialog {
        param(
            [ValidateRange(0, 9)] [int] $SlotIndex = 0
        )
        # Resource 0x152 is the native save-slot selector opened by
        # save_state_dialog. Its fixed controls are list id 1487 and Cancel
        # id 2. A completed native save is selected with the same message and
        # confirmation path already used by the checkpoint capture gate.
        $saveWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the open native save dialog'
        if ($saveWindows -notmatch 'id=1487[^\r\n]*items=10') {
            throw 'open native save dialog did not expose 10 rows'
        }
        $selectSlot = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $SlotIndex `
            -Post)
        if (-not ($selectSlot | Where-Object { $_ -eq 'sent' })) {
            throw ('open native save dialog slot selection failed: ' +
                ($selectSlot -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the open native save confirmation')
        $confirmSave = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmSave | Where-Object { $_ -match '^\d+$' })) {
            throw ('open native save confirmation failed: ' +
                ($confirmSave -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1 class=Button .* visible=True'
        } 'the open native save completion notice')
        $dismissNotice = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($dismissNotice | Where-Object { $_ -match '^\d+$' })) {
            throw ('open native save notice dismissal failed: ' +
                ($dismissNotice -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True'
        } 'the native scene after completing its save dialog')
        return $SlotIndex
    }

    function Get-AudioRequestEvidence {
        param([string] $TraceText)
        $events = @()
        foreach ($line in ($TraceText -split "`r?`n")) {
            if ($line -match ('^audio-request kind=(\S+) action=(\S+) ' +
                    'target=(.*?) value=(-?\d+) detail=(\d+) ' +
                    'flags=0x([0-9a-f]+) muted=(\d+)$')) {
                $events += [pscustomobject] @{
                    kind = $Matches[1]
                    action = $Matches[2]
                    target = $Matches[3]
                    value = [int] $Matches[4]
                    detail = [long] $Matches[5]
                    flags = $Matches[6]
                    muted = [int] $Matches[7]
                }
            }
        }
        $sound = @($events | Where-Object { $_.kind -eq 'sound' })
        $cdAudio = @($events | Where-Object { $_.kind -eq 'cd-audio' })
        $mci = @($events | Where-Object { $_.kind -eq 'mci' })
        $avi = @($events | Where-Object { $_.kind -eq 'avi' })
        $helper = @($events | Where-Object { $_.kind -eq 'music-helper' })
        return ,([ordered] @{
            eventCount = $events.Count
            soundRequestCount = $sound.Count
            soundTargets = @($sound | Where-Object { $_.action -eq 'play' } |
                Select-Object -ExpandProperty target -Unique | Sort-Object)
            cdAudioRequestCount = $cdAudio.Count
            cdPlayTracks = @($cdAudio | Where-Object { $_.action -eq 'play' } |
                Select-Object -ExpandProperty value)
            mciRequestCount = $mci.Count
            mciMessages = @($mci | Select-Object -ExpandProperty detail -Unique |
                Sort-Object)
            aviTargets = @($avi | Where-Object { $_.action -eq 'open' } |
                Select-Object -ExpandProperty target -Unique | Sort-Object)
            musicHelperRequestCount = $helper.Count
            everyRequestMuted = (@($events | Where-Object { $_.muted -ne 1 }).Count -eq 0)
        })
    }

    function Get-LatestStoryClickPoint {
        $trace = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 4194304)
        if ([string]::IsNullOrEmpty($trace)) { return $null }
        $matches = [regex]::Matches(
            $trace,
            '(?m)^dialog-action-query begin map=\d+x\d+ ' +
            'center=(?<x>\d+),(?<y>\d+) window=')
        if ($matches.Count -eq 0) { return $null }
        $match = $matches[$matches.Count - 1]
        return [pscustomobject] @{
            X = [int] $match.Groups['x'].Value
            Y = [int] $match.Groups['y'].Value
        }
    }

    function Get-LatestHoverWaitGameHandle {
        $trace = [string] (Get-RuntimeTraceTailText)
        if ([string]::IsNullOrEmpty($trace)) { return [UInt64] 0 }
        $matches = [regex]::Matches(
            $trace,
            '(?m)^hover-wait phase=begin .*?game=(?<game>[0-9a-fA-F]{8})(?=\s|$)')
        if ($matches.Count -eq 0) { return [UInt64] 0 }
        $match = $matches[$matches.Count - 1]
        return [Convert]::ToUInt64($match.Groups['game'].Value, 16)
    }

    function Get-LatestRenderedUnitPositions {
        $trace = [string] (Get-RuntimeTraceTailText)
        if ([string]::IsNullOrEmpty($trace)) { return @{} }
        # A map refresh emits its rendered units as one contiguous block.
        # Other trace lines delimit a later frame. Parse the newest complete
        # block rather than merging every historical unit: otherwise a unit
        # that was defeated in an earlier round retains its old position and
        # the acceptance driver can incorrectly choose an impossible attack.
        $renderPattern = '^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
            'unit=(?<unit>\d+)\r?$'
        $blocks = [System.Collections.Generic.List[object]]::new()
        $current = [System.Collections.Generic.List[object]]::new()
        foreach ($line in ($trace -split '\r?\n')) {
            $match = [regex]::Match($line, $renderPattern)
            if ($match.Success) {
                $current.Add([pscustomobject] @{
                    X = [int] $match.Groups['x'].Value
                    Y = [int] $match.Groups['y'].Value
                    Unit = [int] $match.Groups['unit'].Value
                })
            } elseif ($current.Count -gt 0) {
                $blocks.Add(@($current))
                $current.Clear()
            }
        }
        if ($current.Count -gt 0) { $blocks.Add(@($current)) }
        if ($blocks.Count -eq 0) { return @{} }

        # A full map refresh establishes which units currently exist. Movement
        # and animation then redraw only affected units. Use the newest
        # multi-unit block as the roster/backplate and overlay every later
        # partial redraw over it. This keeps a moved unit at its new position
        # without preserving a defeated unit that vanished from the newest
        # complete frame.
        $frameIndex = $blocks.Count - 1
        for ($index = $blocks.Count - 1; $index -ge 0; $index--) {
            $block = @($blocks[$index])
            if (@($block.Unit | Select-Object -Unique).Count -gt 1) {
                $frameIndex = $index
                break
            }
        }

        $frame = @($blocks[$frameIndex])
        $roster = @($frame.Unit | Select-Object -Unique)
        $positions = @{}
        foreach ($entry in @($frame)) {
            $positions[$entry.Unit] = [pscustomobject] @{
                X = $entry.X
                Y = $entry.Y
            }
        }
        for ($index = $frameIndex + 1; $index -lt $blocks.Count; $index++) {
            foreach ($entry in @($blocks[$index])) {
                if ($roster -notcontains $entry.Unit) { continue }
                $positions[$entry.Unit] = [pscustomobject] @{
                    X = $entry.X
                    Y = $entry.Y
                }
            }
        }
        Write-Output -NoEnumerate $positions
    }

    function Get-LiveBattleUnitRoster {
        param([switch] $IncludeInactive, [switch] $IncludeAllies)
        # The SvNNs.e5s stream stores class state, not the live 0x24-byte
        # battle-record layout. Read the process's authoritative unit table
        # instead: id at +0, side at +5 (0 player, 1 allied AI, 2 enemy),
        # coordinates at +6/+7, and configuration at +0xC. Allied AI records
        # are skipped unless -IncludeAllies is supplied so existing callers
        # keep their original friendly/enemy view.
        $process = Get-Process -Id $gameProcessId -ErrorAction Stop
        $module = $process.Modules | Where-Object {
            $_.ModuleName -ieq [IO.Path]::GetFileName($process.Path)
        } | Select-Object -First 1
        if ($null -eq $module) {
            throw ('game executable module is unavailable for pid {0}' -f
                $gameProcessId)
        }

        $handle = [CaoCaoAcceptanceMemory]::OpenProcess(
            0x0010, $false, $gameProcessId)
        if ($handle -eq [IntPtr]::Zero) {
            throw ('OpenProcess failed for pid {0}: {1}' -f
                $gameProcessId,
                [Runtime.InteropServices.Marshal]::GetLastWin32Error())
        }
        try {
            $recordCount = 0x73
            $recordSize = 0x24
            $bytes = New-Object byte[] ($recordCount * $recordSize)
            $bytesRead = [UIntPtr]::Zero
            $address = [IntPtr] ($module.BaseAddress.ToInt64() + 0x0B2C50)
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, $address, $bytes,
                    [UIntPtr]::new($bytes.Length), [ref] $bytesRead)) {
                throw ('ReadProcessMemory failed for unit table: {0}' -f
                    [Runtime.InteropServices.Marshal]::GetLastWin32Error())
            }

            $nameCacheKey = '{0}:{1}' -f $gameProcessId,
                $module.BaseAddress.ToInt64()
            if ($script:liveBattleUnitNameCacheKey -ne $nameCacheKey) {
                $names = New-Object string[] $recordCount
                $pointerBytes = New-Object byte[] ($recordCount * 4)
                $pointerBytesRead = [UIntPtr]::Zero
                $nameTableAddress = [IntPtr] (
                    $module.BaseAddress.ToInt64() + 0x08BDB0)
                if ([CaoCaoAcceptanceMemory]::ReadProcessMemory(
                        $handle, $nameTableAddress, $pointerBytes,
                        [UIntPtr]::new($pointerBytes.Length),
                        [ref] $pointerBytesRead)) {
                    $ansi = [Text.Encoding]::GetEncoding(936)
                    $stringBytes = New-Object byte[] 64
                    for ($nameIndex = 0; $nameIndex -lt $recordCount;
                            ++$nameIndex) {
                        $pointer = [BitConverter]::ToUInt32(
                            $pointerBytes, $nameIndex * 4)
                        if ($pointer -eq 0) { continue }
                        $relative = [Int64] $pointer - 0x400000
                        if ($relative -lt 0 -or $relative -gt 0x200000) {
                            continue
                        }
                        $stringAddress = [IntPtr] (
                            $module.BaseAddress.ToInt64() + $relative)
                        $stringRead = [UIntPtr]::Zero
                        if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                                $handle, $stringAddress, $stringBytes,
                                [UIntPtr]::new($stringBytes.Length),
                                [ref] $stringRead)) {
                            continue
                        }
                        $length = 0
                        while ($length -lt $stringBytes.Length -and
                                $stringBytes[$length] -ne 0) {
                            ++$length
                        }
                        if ($length -gt 0) {
                            $names[$nameIndex] = $ansi.GetString(
                                $stringBytes, 0, $length)
                        }
                    }
                }
                $script:liveBattleUnitNames = $names
                $script:liveBattleUnitNameCacheKey = $nameCacheKey

            }

            $roster = [System.Collections.Generic.List[object]]::new()
            if ($null -eq $script:nativeCharacterNamesCache) {
                try {
                    $script:nativeCharacterNamesCache =
                        [CaoCaoAcceptanceResources]::ReadCharacterNames(
                            (Join-Path $nativeDirectoryPath 'Data.e5'))
                } catch {
                    $script:nativeCharacterNamesCache = @()
                }
            }
            for ($unit = 0; $unit -lt $recordCount; ++$unit) {
                $offset = $unit * $recordSize
                $identity = [BitConverter]::ToUInt32($bytes, $offset)
                $side = [int] $bytes[$offset + 0x05]
                $x = [int] $bytes[$offset + 0x06]
                $y = [int] $bytes[$offset + 0x07]
                $config = [int] $bytes[$offset + 0x0C]
                $selectionFlags = [int] $bytes[$offset + 0x0D]
                $status = [int] $bytes[$offset + 0x0E]
                $actionFlags = [int] $bytes[$offset + 0x1E]
                if ($IncludeInactive) {
                    # Battle scripts reserve hidden enemy records with a valid
                    # identity and side but coordinates 255,255/config=1 until
                    # their appearance command runs. They are still part of
                    # the decoded battle objective, unlike zeroed table slots.
                    if ($identity -eq 0) { continue }
                } else {
                    if ($config -ne 2 -or $x -eq 0xFF -or $y -eq 0xFF) {
                        continue
                    }
                }
                if ($side -ne 0 -and $side -ne 2 -and
                        -not ($IncludeAllies -and $side -eq 1)) {
                    continue
                }
                [void] $roster.Add([pscustomobject] @{
                    Unit = $unit
                    Identity = $identity
                    X = $x
                    Y = $y
                    Config = $config
                    SelectionFlags = $selectionFlags
                    Status = $status
                    ActionFlags = $actionFlags
                    CharacterName = if (
                        $identity -lt
                            $script:nativeCharacterNamesCache.Length) {
                        [string] $script:nativeCharacterNamesCache[
                            $identity]
                    } else { '' }
                    Name = if ($null -ne $script:liveBattleUnitNames -and
                        $unit -lt $script:liveBattleUnitNames.Length) {
                        [string] $script:liveBattleUnitNames[$unit]
                    } else { '' }
                    Active = [bool] ($config -eq 2 -and
                        $x -ne 0xFF -and $y -ne 0xFF)
                    Side = if ($side -eq 0) {
                        'friendly'
                    } elseif ($side -eq 1) {
                        'ally'
                    } else {
                        'enemy'
                    }
                })
            }
            return @($roster)
        } finally {
            [void] [CaoCaoAcceptanceMemory]::CloseHandle($handle)
        }
    }

    function Get-LiveBattleOccupiedCells {
        # The native 0x4AF7B8 occupant table is paint-state, not logical
        # occupancy. It can remain one movement frame behind while an action
        # target selector is open: after unit 0 arrives at 25,8 the table can
        # still claim 25,8 is empty and 25,9 is occupied by unit 0. Reading the
        # live 0x24-byte unit records avoids filtering the actor's next legal
        # corridor cell and prevents the positional acceptance driver from
        # repeatedly confirming its current cell forever.
        $occupied = @{}
        foreach ($unitRecord in @(Get-LiveBattleUnitRoster)) {
            if ([int] $unitRecord.Config -ne 2 -or
                    [int] $unitRecord.X -eq 0xFF -or
                    [int] $unitRecord.Y -eq 0xFF) {
                continue
            }
            $occupied[('{0},{1}' -f
                [int] $unitRecord.X, [int] $unitRecord.Y)] = $true
        }
        return $occupied
    }

    function Get-LatestBattleSideUnitSnapshot {
        param([ValidateSet('begin', 'end')] [string] $Boundary)
        $trace = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 4194304)
        if ([string]::IsNullOrEmpty($trace)) { return @() }
        $prefix = 'battle-side-unit-snapshot'
        $startMarker = '{0}-start boundary={1}' -f $prefix, $Boundary
        $start = $trace.LastIndexOf(
            $startMarker, [StringComparison]::Ordinal)
        if ($start -lt 0) { return @() }
        $endMarker = '{0}-end boundary={1}' -f $prefix, $Boundary
        $end = $trace.IndexOf(
            $endMarker, $start, [StringComparison]::Ordinal)
        if ($end -lt $start) { return @() }
        $window = $trace.Substring($start, $end - $start)
        return @([regex]::Matches(
            $window,
            '(?m)^battle-side-unit-snapshot boundary=(?:begin|end) ' +
            'unit=(?<unit>\d+) x=(?<x>\d+) y=(?<y>\d+) ' +
            'config=(?<config>\d+) action_state=(?<action_state>\d+) ' +
            'flags=(?<flags>\d+) status=(?<status>\d+) ' +
            'attack=(?<attack>\d+)\r?$') |
            ForEach-Object {
                [pscustomobject] @{
                    Unit = [int] $_.Groups['unit'].Value
                    X = [int] $_.Groups['x'].Value
                    Y = [int] $_.Groups['y'].Value
                    Config = [int] $_.Groups['config'].Value
                    ActionState = [int] $_.Groups['action_state'].Value
                    Flags = [int] $_.Groups['flags'].Value
                    Status = [int] $_.Groups['status'].Value
                    Attack = [int] $_.Groups['attack'].Value
                }
            })
    }

    function Get-LatestAssignedBattleUnitSnapshots {
        # The live memory table can be observed one update behind the range
        # overlay at the exact frame target selection opens. The trace's
        # assigned snapshots are published from the same native round step as
        # the range and therefore provide the coordinate frame the selector
        # is actually using. Keep the newest assigned record for each unit.
        $trace = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 4194304)
        if ([string]::IsNullOrEmpty($trace)) { return @{} }
        $snapshots = @{}
        foreach ($match in [regex]::Matches(
                $trace,
                '(?m)^battle-side-unit-snapshot boundary=assigned ' +
                'unit=(?<unit>\d+) x=(?<x>\d+) y=(?<y>\d+) ' +
                'config=(?<config>\d+) action_state=(?<action_state>\d+) ' +
                'flags=(?<flags>\d+) status=(?<status>\d+) ' +
                'attack=(?<attack>\d+)\r?$')) {
            $snapshots[[int] $match.Groups['unit'].Value] =
                [pscustomobject] @{
                    Unit = [int] $match.Groups['unit'].Value
                    X = [int] $match.Groups['x'].Value
                    Y = [int] $match.Groups['y'].Value
                    Config = [int] $match.Groups['config'].Value
                    ActionState = [int] $match.Groups['action_state'].Value
                    Flags = [int] $match.Groups['flags'].Value
                    Status = [int] $match.Groups['status'].Value
                    Attack = [int] $match.Groups['attack'].Value
                }
        }
        Write-Output -NoEnumerate $snapshots
    }

    function Get-LatestUnitStatuses {
        $trace = [string] (Get-RuntimeTraceTailText)
        if ([string]::IsNullOrEmpty($trace)) { return @{} }
        $statuses = @{}
        foreach ($match in [regex]::Matches(
                $trace,
                '(?m)^unit-status-snapshot unit=(?<unit>\d+) ' +
                'hp=(?<hp>\d+) resource=(?<resource>\d+) ' +
                'status=(?<status>\d+) flags=(?<flags>\d+) ' +
                'complete=(?<complete>\d+)\r?$')) {
            $statuses[[int] $match.Groups['unit'].Value] = [pscustomobject] @{
                Hp = [int] $match.Groups['hp'].Value
                Resource = [int] $match.Groups['resource'].Value
                Status = [int] $match.Groups['status'].Value
                Flags = [int] $match.Groups['flags'].Value
                Complete = [int] $match.Groups['complete'].Value
            }
        }
        Write-Output -NoEnumerate $statuses
    }

    function Get-PlaythroughActiveUnits {
        $trace = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 4194304)
        if ([string]::IsNullOrEmpty($trace)) { return @() }
        $active = [System.Collections.Generic.List[int]]::new()
        $roundAt = $trace.LastIndexOf(
            'battle-active-round enter', [StringComparison]::Ordinal)
        $roundStart = if ($roundAt -ge 0) { $roundAt } else { 0 }
        $roundWindow = $trace.Substring($roundStart)

        # A candidate-count line is the authoritative end-of-action snapshot.
        # Count zero means the native round has no remaining controllable
        # friendly unit; it must not be replaced by a hard-coded roster.
        $countMatches = [regex]::Matches(
            $roundWindow,
            '(?m)^battle-active-candidate-count value=(?<count>\d+)\r?$')
        if ($countMatches.Count -gt 0) {
            $countMatch = $countMatches[$countMatches.Count - 1]
            $count = [int] $countMatch.Groups['count'].Value
            if ($count -eq 0) { return @() }
            $candidateWindow = $roundWindow.Substring(0, $countMatch.Index)
            foreach ($match in [regex]::Matches(
                    $candidateWindow,
                    '(?m)^battle-active-candidate unit=(?<unit>\d+) ' +
                    'x=\d+ y=\d+\r?$')) {
                [void] $active.Add([int] $match.Groups['unit'].Value)
            }
            return @($active | Select-Object -Last $count -Unique)
        }

        # At the beginning of a new native round, no per-action candidate
        # count has been published yet. The initial scan is the only valid
        # source. The original 0x44E111 scan accepts every record that is not
        # masked by 0x80 and has status 7/configuration 2; it does not filter
        # the 0x0D and 0x1E masks here.
        foreach ($match in [regex]::Matches(
                $roundWindow,
                '(?m)^battle-initial-candidate unit=(?<unit>\d+) ' +
                'x=\d+ y=\d+ selection_flags=\d+ ' +
                'action_flags=\d+\r?$')) {
            if (-not $active.Contains([int] $match.Groups['unit'].Value)) {
                [void] $active.Add([int] $match.Groups['unit'].Value)
            }
        }
        return @($active | Select-Object -Unique)
    }

    function Wait-PlaythroughRoundReady {
        param(
            [ValidateRange(100, 30000)]
            [int] $TimeoutMilliseconds = 15000
        )
        $deadline = (Get-Date).AddMilliseconds($TimeoutMilliseconds)
        do {
            $pendingWaitTail = [string] (Get-RuntimeTraceTailText)
            $pendingWaitBegin = $pendingWaitTail.LastIndexOf(
                'hover-wait phase=begin', [StringComparison]::Ordinal)
            $pendingWaitComplete = $pendingWaitTail.LastIndexOf(
                'hover-wait phase=complete', [StringComparison]::Ordinal)
            if ($pendingWaitBegin -gt $pendingWaitComplete) {
                $pendingWaitPoint = Get-LatestStoryClickPoint
                if ($null -eq $pendingWaitPoint) {
                    $pendingWaitPoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $pendingWaitPoint.X -Y $pendingWaitPoint.Y `
                    -RequireHoverCompletion
                $deadline = (Get-Date).AddMilliseconds($TimeoutMilliseconds)
                Start-Sleep -Milliseconds 100
                continue
            }
            $pendingConfirmation = Get-OpenReadableDialogDescriptor
            if ($null -ne $pendingConfirmation -and
                    [int] $pendingConfirmation.Template -eq 0x0154) {
                [void] (Invoke-OpenFixedConfirmation `
                    -Descriptor $pendingConfirmation)
                $deadline = (Get-Date).AddMilliseconds($TimeoutMilliseconds)
                Start-Sleep -Milliseconds 100
                continue
            }
            $trace = [string] (Get-RuntimeTraceTailText)
            $enterAt = $trace.LastIndexOf(
                'battle-active-round enter', [StringComparison]::Ordinal)
            if ($enterAt -lt 0) { return $true }
            $candidateAt = $trace.LastIndexOf(
                'battle-active-candidate-count value=',
                [StringComparison]::Ordinal)
            $candidateCount = -1
            if ($candidateAt -ge 0) {
                $candidateLineEnd = $trace.IndexOf(
                    [char] 10, $candidateAt, [StringComparison]::Ordinal)
                $candidateLine = if ($candidateLineEnd -gt $candidateAt) {
                    $trace.Substring(
                        $candidateAt, $candidateLineEnd - $candidateAt)
                } else {
                    $trace.Substring($candidateAt)
                }
                if ($candidateLine -match 'value=(?<count>\d+)') {
                    $candidateCount = [int] $Matches['count']
                }
            }
            $actionBeginAt = $trace.LastIndexOf(
                'battle-unit-action begin unit=',
                [StringComparison]::Ordinal)
            $actionEndAt = $trace.LastIndexOf(
                'battle-unit-action end unit=',
                [StringComparison]::Ordinal)
            $blockerAt = [Math]::Max(
                [Math]::Max($enterAt, $candidateAt),
                [Math]::Max($actionBeginAt, $actionEndAt))
            $readyAt = $trace.LastIndexOf(
                'battle-active-round ready', [StringComparison]::Ordinal)
            # execute_selected_unit_action publishes ready only when it returns
            # nonzero. A legitimate result=0 action still returns to the same
            # map loop; its next occupancy selection proves that the loop is
            # accepting map input again.
            $hoverSelectionAt = $trace.LastIndexOf(
                'battle-hover-selected unit=', [StringComparison]::Ordinal)
            if ($readyAt -gt $blockerAt -or
                    $hoverSelectionAt -gt $blockerAt -or
                    ($candidateCount -gt 0 -and
                        $candidateAt -gt [Math]::Max(
                            $enterAt,
                            [Math]::Max($actionBeginAt, $actionEndAt)))) {
                return $true
            }
            Start-Sleep -Milliseconds 25
        } while ((Get-Date) -lt $deadline)
        return $false
    }

    function Get-PlaythroughActiveUnitCells {
        $trace = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 4194304)
        if ([string]::IsNullOrEmpty($trace)) { return @() }
        $roundAt = $trace.LastIndexOf(
            'battle-active-round enter', [StringComparison]::Ordinal)
        $roundStart = if ($roundAt -ge 0) { $roundAt } else { 0 }
        $roundWindow = $trace.Substring($roundStart)

        $countMatches = [regex]::Matches(
            $roundWindow,
            '(?m)^battle-active-candidate-count value=(?<count>\d+)\r?$')
        if ($countMatches.Count -gt 0) {
            $countMatch = $countMatches[$countMatches.Count - 1]
            $count = [int] $countMatch.Groups['count'].Value
            if ($count -eq 0) { return @() }
            $candidateWindow = $roundWindow.Substring(0, $countMatch.Index)
            $candidates = @([regex]::Matches(
                $candidateWindow,
                '(?m)^battle-active-candidate unit=(?<unit>\d+) ' +
                'x=(?<x>\d+) y=(?<y>\d+)\r?$') |
                ForEach-Object {
                    [pscustomobject] @{
                        Unit = [int] $_.Groups['unit'].Value
                        X = [int] $_.Groups['x'].Value
                        Y = [int] $_.Groups['y'].Value
                    }
                })
            return @($candidates | Select-Object -Last $count)
        }

        return @([regex]::Matches(
            $roundWindow,
            '(?m)^battle-initial-candidate unit=(?<unit>\d+) ' +
            'x=(?<x>\d+) y=(?<y>\d+) selection_flags=\d+ ' +
            'action_flags=\d+\r?$') |
            ForEach-Object {
                [pscustomobject] @{
                    Unit = [int] $_.Groups['unit'].Value
                    X = [int] $_.Groups['x'].Value
                    Y = [int] $_.Groups['y'].Value
                }
            })
    }

    function Get-LatestMapCursorTransform {
        $trace = [string] (Get-RuntimeTraceTailText)
        $matches = [regex]::Matches(
            $trace,
            '(?m)^map-cursor-input mouse=-?\d+,-?\d+ ' +
            'origin=(?<origin_x>\d+),(?<origin_y>\d+) ' +
            'viewport=(?<left>-?\d+),(?<top>-?\d+),' +
            '(?<width>\d+),(?<height>\d+)\r?$')
        if ($matches.Count -eq 0) {
            # A large loaded scenario can append more than the one-megabyte
            # tail between its last cursor trace and the round-end action.
            # The cumulative trace is already cached, so recover the most
            # recent native transform without forcing an extra cursor move.
            $trace = [string] (Get-RuntimeTraceText)
            $matches = [regex]::Matches(
                $trace,
                '(?m)^map-cursor-input mouse=-?\d+,-?\d+ ' +
                'origin=(?<origin_x>\d+),(?<origin_y>\d+) ' +
                'viewport=(?<left>-?\d+),(?<top>-?\d+),' +
                '(?<width>\d+),(?<height>\d+)\r?$')
        }
        if ($matches.Count -eq 0) { return $null }
        $match = $matches[$matches.Count - 1]
        return [pscustomobject] @{
            OriginX = [int] $match.Groups['origin_x'].Value
            OriginY = [int] $match.Groups['origin_y'].Value
            ViewportLeft = [int] $match.Groups['left'].Value
            ViewportTop = [int] $match.Groups['top'].Value
            ViewportWidth = [int] $match.Groups['width'].Value
            ViewportHeight = [int] $match.Groups['height'].Value
        }
    }

    function Convert-MapCellToClientPoint {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [Parameter(Mandatory = $true)] $Transform,
            [switch] $Center
        )
        $inset = if ($Center) { 0x18 } else { 0 }
        return [pscustomobject] @{
            X = $X * 0x30 + $inset + $Transform.ViewportLeft -
                $Transform.OriginX
            Y = $Y * 0x30 + $inset + $Transform.ViewportTop -
                $Transform.OriginY
        }
    }

    function Wait-PlaythroughMapSelectionRearmed {
        param(
            [Parameter(Mandatory = $true)]
            [int] $EnterCountBefore,
            [ValidateRange(100, 10000)]
            [int] $TimeoutMilliseconds = 2500
        )
        # A rejected unit-action cell first calls the native title-message
        # routine, then loops back through select_map_interaction. During that
        # interval the map cursor still accepts WM_MOUSEMOVE messages, but the
        # target marker is not running yet. Requiring the next mode-one entry
        # keeps the driver from spending the next target's click on the
        # short-lived error modal.
        $deadline = (Get-Date).AddMilliseconds($TimeoutMilliseconds)
        do {
            $trace = [string] (Get-RuntimeTraceText)
            $enterCount = Get-CumulativeTraceMatchCount `
                -TraceText $trace `
                -Pattern 'map-selection-enter mode=1 ' `
                -Key 'playthrough-map-selection-mode-one'
            if ($enterCount -gt $EnterCountBefore) { return $true }
            Start-Sleep -Milliseconds 25
        } while ((Get-Date) -lt $deadline)
        return $false
    }

    function Sync-PlaythroughTargetMapTransform {
        # Entering target selection may recenter the map without publishing a
        # new map-cursor-input record until the next mouse move. Translating
        # the live unit table through that stale origin sends the acceptance
        # click to the wrong cell and can make a unit walk away from its
        # target. Probe a safe viewport-center point and wait for the native
        # transform record before planning destinations.
        $traceBefore = [string] (Get-RuntimeTraceText)
        $cursorCountBefore = [regex]::Matches(
            $traceBefore, 'map-cursor-input mouse=').Count
        $viewportTransform = Get-LatestMapCursorTransform
        if ($null -eq $viewportTransform) {
            throw 'native map transform is unavailable after target entry'
        }
        $probeX = $viewportTransform.ViewportLeft +
            [int] ($viewportTransform.ViewportWidth / 2)
        $probeY = $viewportTransform.ViewportTop +
            [int] ($viewportTransform.ViewportHeight / 2)
        $probePosition = (($probeY -band 0xffff) -shl 16) -bor
            ($probeX -band 0xffff)
        $probeLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $probePosition `
            -MoveCursor `
            -Post `
            -Activate)
        if (-not ($probeLines | Where-Object { $_ -eq 'sent' })) {
            throw ('playthrough target transform probe failed: ' +
                ($probeLines -join '; '))
        }
        $deadline = (Get-Date).AddSeconds(3)
        do {
            Start-Sleep -Milliseconds 25
            $traceAfter = [string] (Get-RuntimeTraceText)
            $cursorCountAfter = [regex]::Matches(
                $traceAfter, 'map-cursor-input mouse=').Count
            if ($cursorCountAfter -gt $cursorCountBefore) {
                $currentTransform = Get-LatestMapCursorTransform
                if ($null -eq $currentTransform) {
                    throw ('native map transform disappeared after target ' +
                        'selection probe')
                }
                return $currentTransform
            }
        } while ((Get-Date) -lt $deadline)
        throw 'native target selection did not publish the current map transform'
    }

    function Invoke-PlaythroughViewportScroll {
        param(
            [Parameter(Mandatory = $true)]
            [ValidateSet('up', 'down', 'left', 'right')]
            [string] $Direction,
            [ValidateRange(20, 2000)]
            [int] $HoldMilliseconds = 500
        )

        $before = Get-LatestMapCursorTransform
        if ($null -eq $before) {
            throw 'native map transform is unavailable for viewport scrolling'
        }
        $viewportRight = $before.ViewportLeft + $before.ViewportWidth
        $viewportBottom = $before.ViewportTop + $before.ViewportHeight
        $scrollX = $before.ViewportLeft + [int] ($before.ViewportWidth / 2)
        $scrollY = $before.ViewportTop + [int] ($before.ViewportHeight / 2)
        switch ($Direction) {
            'up' { $scrollY = $before.ViewportTop }
            'down' { $scrollY = $viewportBottom - 1 }
            'left' { $scrollX = $before.ViewportLeft }
            'right' { $scrollX = $viewportRight - 1 }
        }

        $safeX = $before.ViewportLeft + [int] ($before.ViewportWidth / 2)
        $safeY = $before.ViewportTop + [int] ($before.ViewportHeight / 2)
        $safePosition = (($safeY -band 0xffff) -shl 16) -bor
            ($safeX -band 0xffff)
        $position = (($scrollY -band 0xffff) -shl 16) -bor
            ($scrollX -band 0xffff)
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $position `
            -MoveCursor `
            -Activate)
        if (-not ($lines | Where-Object { $_ -eq 'sent' })) {
            throw ('playthrough viewport scroll {0} failed: {1}' -f
                $Direction, ($lines -join '; '))
        }
        Start-Sleep -Milliseconds $HoldMilliseconds
        $centreLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $safePosition `
            -MoveCursor)
        if (-not ($centreLines | Where-Object { $_ -eq 'sent' })) {
            throw ('playthrough viewport scroll {0} stop failed: {1}' -f
                $Direction, ($centreLines -join '; '))
        }
        Start-Sleep -Milliseconds 250
        $after = Get-LatestMapCursorTransform
        return $null -ne $after -and
            ($after.OriginX -ne $before.OriginX -or
                $after.OriginY -ne $before.OriginY)
    }

    function Invoke-StoryMouseClick {
        param(
            [Nullable[int]] $X = $null,
            [Nullable[int]] $Y = $null,
            [switch] $Synchronous,
            [switch] $WaitForMapCursor,
            [switch] $SyntheticCursor,
            [switch] $ExactCursor
        )
        if ($null -eq $X -or $null -eq $Y) {
            $point = Get-LatestStoryClickPoint
            if ($null -ne $point) {
                $X = $point.X
                $Y = $point.Y
            } else {
                $X = 0x140
                $Y = 0xDC
            }
        }
        $packedPosition = (($Y -band 0xffff) -shl 16) -bor
            ($X -band 0xffff)
        $mapCursorMode = $WaitForMapCursor -or $SyntheticCursor
        $hoverWindowHandle = [UInt64] 0
        if (-not $mapCursorMode) {
            $hoverWindowHandle = Get-LatestHoverWaitGameHandle
        }
        # Real mouse clicks are preceded by WM_MOUSEMOVE. The readable map
        # cursor is recalculated from that message; posting only the button
        # transition can make target selection observe the previous cell.
        if ($mapCursorMode) {
            # map_cursor_position traces a coordinate only when it differs
            # from the previous message. Posting a click at a coordinate that
            # was already observed therefore proves nothing to this harness.
            # Queue a one-pixel neighbour first so the following target move
            # is guaranteed to publish a new cursor trace, regardless of the
            # coordinate that happened to be current before this click. Exact
            # target-selection retries use the same reset: after a rejected
            # neighbour, the native selector has rebuilt its loop and may not
            # publish the old cursor coordinate again.
            $safeX = if ($X -eq 0) { 1 } else { $X - 1 }
            $safePosition = (($Y -band 0xffff) -shl 16) -bor
                ($safeX -band 0xffff)
            $safeLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0200 `
                -LParam $safePosition `
                -MoveCursor `
                -Activate)
            if (-not ($safeLines | Where-Object { $_ -eq 'sent' })) {
                throw ('story cursor reset command failed: ' +
                    ($safeLines -join '; '))
            }
        }
        if ($mapCursorMode) {
            $moveArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 0
                WindowMatchControlId = 113
                Message = 0x0200
                LParam = $packedPosition
                MoveCursor = $true
                Activate = $true
            }
            $moveLines = @(& $controlInvoker @moveArguments)
            if (-not ($moveLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('story mouse-move command failed: ' +
                    ($moveLines -join '; '))
            }
            $cursorDeadline = (Get-Date).AddSeconds(2)
            $cursorObserved = $false
            do {
                $cursorTrace = [string] (Get-RuntimeTraceText)
                $cursorInputs = [regex]::Matches(
                    $cursorTrace,
                    'map-cursor-input mouse=(?<x>-?\d+),(?<y>-?\d+) ')
                if ($cursorInputs.Count -gt 0) {
                    $lastCursor = $cursorInputs[$cursorInputs.Count - 1]
                    if ([int] $lastCursor.Groups['x'].Value -eq $X -and
                            [int] $lastCursor.Groups['y'].Value -eq $Y) {
                        $cursorObserved = $true
                        break
                    }
                }
                Start-Sleep -Milliseconds 20
            } while ((Get-Date) -lt $cursorDeadline)
            if (-not $cursorObserved) {
                $interruptTrace = [string] (Get-RuntimeTraceText)
                $interruptBegins = ([regex]::Matches(
                    $interruptTrace, 'readable-dialog-box begin ')).Count
                $interruptEnds = ([regex]::Matches(
                    $interruptTrace, 'readable-dialog-box end ')).Count
                if ($interruptBegins -gt $interruptEnds) {
                    $script:playthroughDialogInterrupted = $true
                    return
                }
                throw ('native map cursor did not consume mouse={0},{1}' -f
                    $X, $Y)
            }
        }
        $clickArguments = @{
            ProcessId = $gameProcessId
            DesktopName = $desktopName
            ControlId = 0
            WindowMatchControlId = 113
            LParam = $packedPosition
            LeftClick = $true
            Activate = $true
        }
        if ($mapCursorMode) {
            $clickArguments.MoveCursor = $true
        } else {
            # Story controls do not read the map cursor. Emit the normal
            # move-before-click sequence inside one hidden-desktop worker;
            # starting a separate PowerShell process for WM_MOUSEMOVE made
            # every dialogue click dominate acceptance runtime.
            $clickArguments.MoveBeforeClick = $true
            $clickArguments.MoveBeforeClickDelayMilliseconds = 120
            if ($hoverWindowHandle -eq 0) {
                $clickArguments.PostMoveBeforeClick = $true
            }
        }
        if ($hoverWindowHandle -ne 0) {
            $clickArguments.WindowHandle = $hoverWindowHandle
        } elseif (-not $Synchronous) {
            $clickArguments.Post = $true
        }
        $clickLines = @(& $controlInvoker @clickArguments)
        if (-not ($clickLines | Where-Object { "$_" -eq 'sent' })) {
            throw ('story mouse-click command failed: ' +
                ($clickLines -join '; '))
        }
    }

    function Invoke-PlaythroughMapClick {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [switch] $Synchronous
        )
        if ($Synchronous) {
            Invoke-StoryMouseClick -X $X -Y $Y -Synchronous `
                -SyntheticCursor
        } else {
            Invoke-StoryMouseClick -X $X -Y $Y -WaitForMapCursor
        }
    }

    function Invoke-PlaythroughTargetDownOnly {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y
        )
        $position = (($Y -band 0xffff) -shl 16) -bor
            ($X -band 0xffff)
        # Native target selection completes on the left-button-down state and
        # immediately enters the modal action dialog. Its recovered loop sends
        # the matching synthetic release after that dialog returns. Delivering
        # another release to the disabled parent during the modal loop bypasses
        # native modality and is consumed as the menu's wait command.
        # Native target entry publishes an activation release asynchronously.
        # Wait for the input queue to become quiet before injecting the next
        # physical sequence; otherwise its release can arrive between the move
        # and button-down below and leave target selection waiting forever.
        $lastMouseSignature = ''
        $stableSince = Get-Date
        $settleDeadline = (Get-Date).AddSeconds(2)
        do {
            $mouseTail = [string] (Get-RuntimeTraceTailText -MaximumLength 65536)
            $mouseMessages = [regex]::Matches(
                $mouseTail, '(?m)^mouse-button .*?(?:\r?\n|$)')
            $signature = if ($mouseMessages.Count -eq 0) { '' } else {
                '{0}:{1}' -f
                    $mouseMessages[$mouseMessages.Count - 1].Index,
                    $mouseMessages[$mouseMessages.Count - 1].Value
            }
            if ($signature -ne $lastMouseSignature) {
                $lastMouseSignature = $signature
                $stableSince = Get-Date
            } elseif (((Get-Date) - $stableSince).TotalMilliseconds -ge 150) {
                break
            }
            Start-Sleep -Milliseconds 20
        } while ((Get-Date) -lt $settleDeadline)

        $resetX = if ($X -eq 0) { 1 } else { $X - 1 }
        $resetPosition = (($Y -band 0xffff) -shl 16) -bor
            ($resetX -band 0xffff)
        $cursorInputsBefore = [regex]::Matches(
            (Get-RuntimeTraceText),
            'map-cursor-input mouse=(?<x>-?[0-9]+),(?<y>-?[0-9]+) ')
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $resetPosition `
            -MoveCursor `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
            throw ('playthrough target cursor reset failed: ' +
                ($lines -join '; '))
        }
        $resetDeadline = (Get-Date).AddSeconds(2)
        $resetObserved = $false
        do {
            Start-Sleep -Milliseconds 20
            $cursorInputs = [regex]::Matches(
                (Get-RuntimeTraceText),
                'map-cursor-input mouse=(?<x>-?[0-9]+),(?<y>-?[0-9]+) ')
            if ($cursorInputs.Count -gt $cursorInputsBefore.Count) {
                $latestCursor = $cursorInputs[$cursorInputs.Count - 1]
                $resetObserved =
                    [int] $latestCursor.Groups['x'].Value -eq $resetX -and
                    [int] $latestCursor.Groups['y'].Value -eq $Y
            }
        } while (-not $resetObserved -and (Get-Date) -lt $resetDeadline)
        if (-not $resetObserved) {
            throw ('native target cursor did not consume reset mouse={0},{1}' -f
                $resetX, $Y)
        }

        $targetInputsBefore = [regex]::Matches(
            (Get-RuntimeTraceText),
            'map-cursor-input mouse=(?<x>-?[0-9]+),(?<y>-?[0-9]+) ')
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $position `
            -MoveCursor `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
            throw ('playthrough target cursor move failed: ' +
                ($lines -join '; '))
        }
        # WM_MOUSEMOVE and WM_LBUTTONDOWN are separate queued messages. The
        # native selector must first publish this cell; posting the button-down
        # immediately afterwards can make it confirm the previous cell and
        # release the mouse at a third coordinate. This was a harness race, not
        # recovered product input logic.
        $cursorDeadline = (Get-Date).AddSeconds(2)
        $cursorObserved = $false
        do {
            Start-Sleep -Milliseconds 20
            $cursorInputs = [regex]::Matches(
                (Get-RuntimeTraceText),
                'map-cursor-input mouse=(?<x>-?[0-9]+),(?<y>-?[0-9]+) ')
            if ($cursorInputs.Count -gt $targetInputsBefore.Count) {
                $latestCursor = $cursorInputs[$cursorInputs.Count - 1]
                $cursorObserved =
                    [int] $latestCursor.Groups['x'].Value -eq $X -and
                    [int] $latestCursor.Groups['y'].Value -eq $Y
            }
        } while (-not $cursorObserved -and (Get-Date) -lt $cursorDeadline)
        if (-not $cursorObserved) {
            throw ('native target cursor did not consume mouse={0},{1}' -f
                $X, $Y)
        }
        Start-Sleep -Milliseconds 40
        $confirmationProgressPattern =
            '(?m)^(?:map-selection-state first=1 |' +
            'action-target-cursor=|selected-unit-action target-select |' +
            'battle-unit-action end )'
        $confirmationTraceBefore = [string] (Get-RuntimeTraceText)
        $confirmationProgressBefore = Get-CumulativeTraceMatchCount `
            -TraceText $confirmationTraceBefore `
            -Pattern $confirmationProgressPattern `
            -Key 'target-confirmation-progress'
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0201 `
            -LParam $position `
            -MoveCursor `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
            throw ('playthrough target confirmation failed: ' +
                ($lines -join '; '))
        }
        # PostMessage delivery itself can be dropped while the hidden desktop
        # is servicing the camera/map refresh. The trace shows the cursor move
        # consumed but no button transition at all. Retry the same down event
        # only when the native selector has published no resulting state; this
        # is distinct from a rejected destination, which emits first=1 or an
        # action-target-cursor record and is left for the normal evaluator.
        $confirmationDeadline = (Get-Date).AddMilliseconds(750)
        $confirmationObserved = $false
        do {
            Start-Sleep -Milliseconds 20
            $confirmationTrace = [string] (Get-RuntimeTraceText)
            $confirmationProgressAfter = Get-CumulativeTraceMatchCount `
                -TraceText $confirmationTrace `
                -Pattern $confirmationProgressPattern `
                -Key 'target-confirmation-progress'
            if ($confirmationProgressAfter -gt
                    $confirmationProgressBefore) {
                $confirmationObserved = $true
                break
            }
        } while ((Get-Date) -lt $confirmationDeadline)
        if (-not $confirmationObserved) {
            $lines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0201 `
                -LParam $position `
                -MoveCursor `
                -Post `
                -Activate)
            if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
                throw ('playthrough target confirmation retry failed: ' +
                    ($lines -join '; '))
            }
        }
    }

    function Invoke-PlaythroughDialogueClick {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [switch] $RequireHoverCompletion
        )
        # Fixed confirmations are Win32 command dialogs, not story surfaces.
        # They have a PE-defined button at a stable ID and must not be closed by
        # a synthetic click at the most recent story dialog centre. Route every
        # caller through the native button so coordinate reuse cannot turn a
        # valid post-hit message into a series of no-op acknowledgements.
        $openFixedConfirmation = Get-OpenReadableDialogDescriptor
        if ($null -ne $openFixedConfirmation -and
                [int] $openFixedConfirmation.Template -eq 0x0154) {
            [void] (Invoke-OpenFixedConfirmation `
                -Descriptor $openFixedConfirmation)
            return
        }
        if ($null -ne $openFixedConfirmation -and
                [int] $openFixedConfirmation.Template -eq 0x00C1) {
            $script:playthroughNativeTerminalHandoff = [ordered] @{
                template = [int] $openFixedConfirmation.Template
                source = if ($RequireHoverCompletion) {
                    'hover-acknowledgement'
                } else {
                    'story-dialog-poll'
                }
            }
            Write-Output ('playthrough reached the native startup dialog ' +
                'after battle input; preserving the ' +
                'terminal handoff for native-result decoding')
            return
        }
        # action-restore hover waits inspect the real hidden-desktop cursor,
        # but do not run map-cursor coordinate conversion. Move the cursor and
        # click without requiring a map-cursor trace that this modal
        # path never emits.
        $position = (($Y -band 0xffff) -shl 16) -bor
            ($X -band 0xffff)
        $completionBefore = 0
        $windowHandle = [UInt64] 0
        if ($RequireHoverCompletion) {
            $traceBefore = [string] (Get-RuntimeTraceText)
            $latestBeginAt = $traceBefore.LastIndexOf(
                'hover-wait phase=begin', [StringComparison]::Ordinal)
            $latestCompleteAt = $traceBefore.LastIndexOf(
                'hover-wait phase=complete', [StringComparison]::Ordinal)
            if ($latestCompleteAt -gt $latestBeginAt) {
                # A prior acknowledgement and the native scene progression can
                # win the race against the caller's poll. The wait is already
                # gone; adding another click would land in the next script step.
                return
            }
            $completionBefore = Get-CumulativeTraceMatchCount `
                -TraceText $traceBefore -Pattern 'hover-wait phase=complete'
            $windowHandle = Get-LatestHoverWaitGameHandle
            if ($windowHandle -eq 0) {
                throw 'playthrough hover acknowledgement has no native window'
            }
        }
        for ($attempt = 1; $attempt -le 4; ++$attempt) {
            if ($RequireHoverCompletion -and $attempt -ge 2) {
                # A hover wait that observed a transient GetActiveWindow()==0
                # leaves the game window inactive; cursor_window_state then
                # returns 0 for every press. Re-activate the exact game window
                # before retrying the synthetic press/release pair.
                [void] @(& $controlInvoker `
                    -ProcessId $gameProcessId `
                    -DesktopName $desktopName `
                    -ControlId 0 `
                    -WindowMatchControlId 113 `
                    -WindowHandle $windowHandle `
                    -Message 0x0000 `
                    -WParam 0 `
                    -LParam 0 `
                    -Activate $true)
                Start-Sleep -Milliseconds 80
            }
            if ($RequireHoverCompletion -and $attempt -le 2) {
                # The native hover wait observes two distinct states: button
                # down (1) exits its polling loop, then button up (3) ends the
                # follow-up wait. Send them as separate posted messages so a
                # fast synthetic down/up pair cannot coalesce before the
                # native loop pumps the queue.
                # The hover wait must observe a fresh down state before its
                # release. Queue the down transition, then wait for the native
                # cursor-state trace to prove that the game consumed it before
                # queueing the release. A fixed delay can still lose the down
                # transition when the native loop pumps down and up together.
                #
                # The wait only recognises button transitions while
                # GetActiveWindow() still names the game. Re-activating from
                # the helper process during the wait can transiently leave the
                # game thread with no active window, which makes both physical
                # button states permanently invisible. The trace that emitted
                # this wait already identified the active game window, and the
                # exact WindowHandle below targets that same window, so the
                # button transition must not issue another activation.
                # A released button state alone is not enough in every native
                # map mode: the hover loop also needs the client cursor to be
                # published for the main window before it observes a fresh
                # press. Exercise the same move-then-press sequence as a real
                # mouse, while leaving the window active throughout the wait.
                $moveArguments = @{
                    ProcessId = $gameProcessId
                    DesktopName = $desktopName
                    ControlId = 0
                    WindowMatchControlId = 113
                    Message = 0x0200
                    WParam = 0
                    LParam = $position
                    MoveCursor = $true
                    Activate = $false
                    WindowHandle = $windowHandle
                    Post = $true
                }
                # cursor_interaction_code snapshots the global mouse tracker
                # before cursor_window_state pumps one more queued message and
                # writes the local snapshot back. If move and button-down are
                # both pending, that second pump consumes the down transition
                # and the snapshot write-back restores the old released state.
                # Wait until the game window has consumed the move before
                # queueing the press, matching real hardware pacing.
                $moveMessageBefore = Get-CumulativeTraceMatchCount `
                    -TraceText ([string] (Get-RuntimeTraceText)) `
                    -Pattern 'mouse-button .*message=0200\b'
                $moveLines = @(& $controlInvoker @moveArguments)
                if (-not ($moveLines | Where-Object { $_ -eq 'sent' })) {
                    throw ('playthrough dialogue button-move failed: ' +
                        ($moveLines -join '; '))
                }
                $moveMessageDeadline = (Get-Date).AddSeconds(3)
                $moveMessageObserved = $false
                do {
                    Start-Sleep -Milliseconds 25
                    $moveMessageAfter = Get-CumulativeTraceMatchCount `
                        -TraceText ([string] (Get-RuntimeTraceText)) `
                        -Pattern 'mouse-button .*message=0200\b'
                    if ($moveMessageAfter -gt $moveMessageBefore) {
                        $moveMessageObserved = $true
                        break
                    }
                } while ((Get-Date) -lt $moveMessageDeadline)
                if (-not $moveMessageObserved) {
                    Write-Output ('playthrough hover move message was not ' +
                        "observed on attempt $attempt")
                }
                $downMessageBefore = Get-CumulativeTraceMatchCount `
                    -TraceText ([string] (Get-RuntimeTraceText)) `
                    -Pattern 'mouse-button .*message=0201\b'
                $downArguments = @{
                    ProcessId = $gameProcessId
                    DesktopName = $desktopName
                    ControlId = 0
                    WindowMatchControlId = 113
                    Message = 0x0201
                    WParam = 1
                    LParam = $position
                    MoveCursor = $true
                    Activate = $false
                    WindowHandle = $windowHandle
                    Post = $true
                }
                $downLines = @(& $controlInvoker @downArguments)
                if (-not ($downLines | Where-Object { $_ -eq 'sent' })) {
                    throw ('playthrough dialogue button-down failed: ' +
                        ($downLines -join '; '))
                }
                $downSentAt = Get-Date
                $downDeadline = (Get-Date).AddSeconds(3)
                $downObserved = $false
                do {
                    Start-Sleep -Milliseconds 25
                    $downMessageAfter = Get-CumulativeTraceMatchCount `
                        -TraceText ([string] (Get-RuntimeTraceText)) `
                        -Pattern 'mouse-button .*message=0201\b'
                    if ($downMessageAfter -gt $downMessageBefore) {
                        $downObserved = $true
                        break
                    }
                } while ((Get-Date) -lt $downDeadline)
                if (-not $downObserved) {
                    Write-Output ('playthrough hover down message was not ' +
                        "observed on attempt $attempt")
                }
                # Keep the press latched across at least one native timing
                # window; seeing the down trace alone does not prove that the
                # hover loop has sampled it before the synthetic release.
                $minimumHoldMilliseconds = 500
                $holdElapsedMilliseconds =
                    ((Get-Date) - $downSentAt).TotalMilliseconds
                if ($holdElapsedMilliseconds -lt $minimumHoldMilliseconds) {
                    Start-Sleep -Milliseconds ([int] (
                        $minimumHoldMilliseconds - $holdElapsedMilliseconds))
                }
                $upArguments = @{
                    ProcessId = $gameProcessId
                    DesktopName = $desktopName
                    ControlId = 0
                    WindowMatchControlId = 113
                    Message = 0x0202
                    WParam = 0
                    LParam = $position
                    Activate = $false
                    WindowHandle = $windowHandle
                    Post = $true
                }
                $upLines = @(& $controlInvoker @upArguments)
                if (-not ($upLines | Where-Object { $_ -eq 'sent' })) {
                    throw ('playthrough dialogue button-up failed: ' +
                        ($upLines -join '; '))
                }
            } else {
            $invokerArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 0
                WindowMatchControlId = 113
                LParam = $position
                MoveCursor = $true
                LeftClick = $true
                Activate = $true
                ClickHoldMilliseconds = 600
            }
            if ($windowHandle -ne 0) {
                $invokerArguments.WindowHandle = $windowHandle
            }
            if ($attempt -eq 3) {
                # Synthetic SendMessage can be ignored when the hidden native
                # dialog owns capture. Fall back once to a real queued mouse
                # event on the hidden desktop before trying a posted message.
                $invokerArguments.PhysicalClick = $true
                $invokerArguments.LeftClick = $false
            } elseif ($attempt -eq 4) {
                $invokerArguments.Post = $true
            }
            # Use the synchronous click path for blocking action-restore waits.
            # Posting can outlive the exact native window state that emitted the
            # wait and leave the game parked before the next input phase.
            $lines = @(& $controlInvoker @invokerArguments)
            if (-not ($lines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough dialogue click failed: ' +
                    ($lines -join '; '))
            }
            }
            if (-not $RequireHoverCompletion) {
                Start-Sleep -Milliseconds 120
                return
            }

            $completionDeadline = (Get-Date).AddSeconds(8)
            $hoverCompleted = $false
            $nextHoverReleaseRepost = (Get-Date).AddMilliseconds(450)
            do {
                Start-Sleep -Milliseconds 50
                if ((Get-Date) -ge $nextHoverReleaseRepost) {
                    # The native hover wait snapshots the mouse tracker and
                    # writes it back after its inner pump. A release that the
                    # inner pump consumes is overwritten by the stale snapshot
                    # and the wait stays latched on the pressed state. Re-post
                    # the release periodically so one of them is consumed by
                    # the outer pump and ends the wait.
                    [void] @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 0 `
                        -WindowMatchControlId 113 `
                        -Message 0x0202 `
                        -WParam 0 `
                        -LParam $position `
                        -WindowHandle $windowHandle `
                        -Post)
                    $nextHoverReleaseRepost = (Get-Date).AddMilliseconds(350)
                }
                $traceAfter = [string] (Get-RuntimeTraceText)
                $completionAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $traceAfter -Pattern 'hover-wait phase=complete'
                if ($completionAfter -gt $completionBefore) {
                    $hoverCompleted = $true
                    break
                }
            } while ((Get-Date) -lt $completionDeadline)
            if ($hoverCompleted) {
                # The native wait treats a loss of GetActiveWindow() as a
                # completed interaction. A synthetic click can therefore
                # close the wait with left=1/2/5/6 still latched. The next
                # battle action then runs with a permanently held mouse
                # button and never publishes its end transition. Recover the
                # exact native window before accepting the acknowledgement.
                $completionTrace = [string] (Get-RuntimeTraceTailText `
                    -MaximumLength 1048576)
                $completionRecords = [regex]::Matches(
                    $completionTrace,
                    ('(?m)^hover-wait phase=complete .*?' +
                        'game=(?<game>[0-9a-fA-F]{8}) ' +
                        'active=(?<active>[0-9a-fA-F]{8}) .*?' +
                        'left=(?<left>[0-9a-fA-F]{8}) '))
                $completionRecord = if ($completionRecords.Count -gt 0) {
                    $completionRecords[$completionRecords.Count - 1]
                } else {
                    $null
                }
                if ($null -ne $completionRecord) {
                    $completedGame = [Convert]::ToUInt32(
                        $completionRecord.Groups['game'].Value, 16)
                    $completedActive = [Convert]::ToUInt32(
                        $completionRecord.Groups['active'].Value, 16)
                    $completedLeft = [Convert]::ToUInt32(
                        $completionRecord.Groups['left'].Value, 16)
                    $leftIsLatched = $completedLeft -in @(1, 2, 5, 6)
                    if ($completedActive -ne $completedGame -or
                            $leftIsLatched) {
                        $releaseLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 0 `
                            -WindowMatchControlId 113 `
                            -WindowHandle $windowHandle `
                            -Message 0x0202 `
                            -WParam 0 `
                            -LParam $position `
                            -Activate)
                        if (-not ($releaseLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('playthrough hover release recovery ' +
                                'failed: ' + ($releaseLines -join '; '))
                        }
                        Start-Sleep -Milliseconds 120
                    }
                }
                return
            }
        }
        throw 'playthrough hover acknowledgement did not complete'
    }

    function Invoke-PlaythroughMapHover {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [Nullable[int]] $Unit = $null
        )
        # Movement, attack and other combat commands can start an
        # action-restore dialogue before the next map frame. That hover-wait
        # owns input, so posting WM_MOUSEMOVE to the map is consumed by the
        # modal and never reaches the map cursor. Acknowledge the exact native
        # wait and let the playthrough loop resume after it closes.
        $hoverTrace = [string] (Get-RuntimeTraceTailText)
        $pendingHoverBegin = $hoverTrace.LastIndexOf(
            'hover-wait phase=begin', [StringComparison]::Ordinal)
        $pendingHoverComplete = $hoverTrace.LastIndexOf(
            'hover-wait phase=complete', [StringComparison]::Ordinal)
        if ($pendingHoverBegin -gt $pendingHoverComplete) {
            $dialoguePoint = Get-LatestStoryClickPoint
            if ($null -eq $dialoguePoint) {
                $dialoguePoint = [pscustomobject] @{
                    X = 0x140
                    Y = 0xDC
                }
            }
            Invoke-PlaythroughDialogueClick `
                -X $dialoguePoint.X -Y $dialoguePoint.Y `
                -RequireHoverCompletion
            Start-Sleep -Milliseconds 80
            return $false
        }
        # A rejected destination can end native target selection after the
        # test sent WM_LBUTTONDOWN but before a matching physical release
        # reached the map loop. Moving over an adjacent friendly unit while
        # that left-button transition is still latched starts that unit's
        # action, even though the test only intended to hover a different
        # unit. Close the outstanding hardware transition at its original
        # map point before issuing any cursor move. The release is sent to
        # the same client coordinate as the down transition so crossing an
        # occupied cell cannot manufacture a new action.
        $buttonTail = [string] (Get-RuntimeTraceTailText `
            -MaximumLength 262144)
        $buttonMessages = [regex]::Matches(
            $buttonTail,
            '(?m)^mouse-button .*?message=(?<message>[0-9a-fA-F]{4}) ' +
                'coordinates=(?<coordinates>[0-9a-fA-F]{8}) .*?(?:\r?\n|$)')
        if ($buttonMessages.Count -gt 0) {
            $lastButtonMessage = $buttonMessages[
                $buttonMessages.Count - 1]
            $lastButtonState =
                $lastButtonMessage.Groups['message'].Value.ToLowerInvariant()
            if ($lastButtonState -eq '0201' -or
                    $lastButtonState -eq '0203') {
                $lastPressCoordinates = [Convert]::ToUInt32(
                    $lastButtonMessage.Groups[
                        'coordinates'].Value, 16)
                $releaseLines = @(& $controlInvoker `
                    -ProcessId $gameProcessId `
                    -DesktopName $desktopName `
                    -ControlId 0 `
                    -WindowMatchControlId 113 `
                    -Message 0x0202 `
                    -WParam 0 `
                    -LParam $lastPressCoordinates `
                    -Activate)
                if (-not ($releaseLines |
                        Where-Object { $_ -eq 'sent' })) {
                    throw ('playthrough outstanding left-button release ' +
                        'failed: ' + ($releaseLines -join '; '))
                }
                $releaseDeadline = (Get-Date).AddSeconds(1)
                do {
                    Start-Sleep -Milliseconds 20
                    $releaseTail = [string] (Get-RuntimeTraceTailText `
                        -MaximumLength 262144)
                    $releaseMessages = [regex]::Matches(
                        $releaseTail,
                        '(?m)^mouse-button .*?message=(?<message>' +
                            '[0-9a-fA-F]{4}) .*?(?:\r?\n|$)')
                    if ($releaseMessages.Count -gt 0 -and
                            $releaseMessages[
                                $releaseMessages.Count - 1].Groups[
                                    'message'].Value -eq '0202') {
                        break
                    }
                } while ((Get-Date) -lt $releaseDeadline)
                if ($releaseMessages.Count -eq 0 -or
                        $releaseMessages[
                            $releaseMessages.Count - 1].Groups[
                                'message'].Value -ne '0202') {
                    throw 'native map loop did not consume the outstanding left-button release'
                }
                # Let the active round observe the released interaction state
                # before the next WM_MOUSEMOVE can update previous_unit.
                Start-Sleep -Milliseconds 120
            }
        }
        if ($null -ne $Unit) {
            $hoverTransform = Get-LatestMapCursorTransform
            $liveUnit = @(Get-LiveBattleUnitRoster | Where-Object {
                [int] $_.Unit -eq [int] $Unit
            }) | Select-Object -First 1
            if ($null -ne $hoverTransform -and $null -ne $liveUnit) {
                $hoverPoint = Convert-MapCellToClientPoint `
                    -X ([int] $liveUnit.X) -Y ([int] $liveUnit.Y) `
                    -Transform $hoverTransform
                # The native camera can move between the caller's activation
                # check and this hover. Always bind the cursor to the live
                # unit after resolving the current transform, otherwise an
                # old client position can address a different overlapping
                # cell once the viewport origin changes.
                $X = [int] $hoverPoint.X
                $Y = [int] $hoverPoint.Y
                $hoverDirection = $null
                if ($hoverPoint.Y -le
                        ($hoverTransform.ViewportTop + 0x30)) {
                    $hoverDirection = 'up'
                } elseif ($hoverPoint.Y -ge
                        ($hoverTransform.ViewportTop +
                            $hoverTransform.ViewportHeight - 0x30)) {
                    $hoverDirection = 'down'
                } elseif ($hoverPoint.X -le
                        ($hoverTransform.ViewportLeft + 0x30)) {
                    $hoverDirection = 'left'
                } elseif ($hoverPoint.X -ge
                        ($hoverTransform.ViewportLeft +
                            $hoverTransform.ViewportWidth - 0x30)) {
                    $hoverDirection = 'right'
                }
                if ($null -ne $hoverDirection) {
                    (Invoke-PlaythroughViewportScroll `
                        -Direction $hoverDirection) | Out-Null
                    Start-Sleep -Milliseconds 200
                    $hoverTransform = Get-LatestMapCursorTransform
                    $hoverPoint = Convert-MapCellToClientPoint `
                        -X ([int] $liveUnit.X) -Y ([int] $liveUnit.Y) `
                        -Transform $hoverTransform
                    $X = [int] $hoverPoint.X
                    $Y = [int] $hoverPoint.Y
                }
            }
        }
        $selectionPattern = if ($null -eq $Unit) {
            $null
        } else {
            '(?m)^battle-hover-selected unit=' +
                [regex]::Escape([string] $Unit) + '\r?$'
        }
        $selectionBefore = if ($null -eq $selectionPattern) {
            0
        } else {
            Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) `
                -Pattern $selectionPattern
        }
        # Native active-round selection starts from cursor occupancy updates,
        # not from a click on the unit. The camera can advance by one tile
        # between reading its transform and delivering the final cursor move.
        # Close the loop against the native candidate cell instead of trusting
        # a calculated client coordinate: only click after the game reports the
        # requested unit's live map cell.
        $cursorTargetMatched = $false
        # A native round transition can briefly publish its initial candidate
        # roster before the map begins pumping cursor updates again. Keep the
        # target fixed while waiting for that short transition instead of
        # letting the outer battle driver manufacture a new action.
        $cursorAttemptLimit = if ($null -eq $Unit) { 1 } else { 30 }
        for ($cursorAttempt = 0;
                $cursorAttempt -lt $cursorAttemptLimit;
                ++$cursorAttempt) {
            if ($null -ne $Unit) {
                $targetTransform = Get-LatestMapCursorTransform
                $targetUnit = @(Get-LiveBattleUnitRoster | Where-Object {
                    [int] $_.Unit -eq [int] $Unit
                }) | Select-Object -First 1
                if ($null -eq $targetTransform -or $null -eq $targetUnit) {
                    throw (('native map transform or live unit={0} is ' +
                        'unavailable while hovering') -f $Unit)
                }
                $targetPoint = Convert-MapCellToClientPoint `
                    -X ([int] $targetUnit.X) -Y ([int] $targetUnit.Y) `
                    -Transform $targetTransform
                $targetDirection = $null
                if ($targetPoint.Y -le
                        ($targetTransform.ViewportTop + 0x30)) {
                    $targetDirection = 'up'
                } elseif ($targetPoint.Y -ge
                        ($targetTransform.ViewportTop +
                            $targetTransform.ViewportHeight - 0x30)) {
                    $targetDirection = 'down'
                } elseif ($targetPoint.X -le
                        ($targetTransform.ViewportLeft + 0x30)) {
                    $targetDirection = 'left'
                } elseif ($targetPoint.X -ge
                        ($targetTransform.ViewportLeft +
                            $targetTransform.ViewportWidth - 0x30)) {
                    $targetDirection = 'right'
                }
                if ($null -ne $targetDirection) {
                    (Invoke-PlaythroughViewportScroll `
                        -Direction $targetDirection) | Out-Null
                    Start-Sleep -Milliseconds 120
                    $targetTransform = Get-LatestMapCursorTransform
                    $targetPoint = Convert-MapCellToClientPoint `
                        -X ([int] $targetUnit.X) -Y ([int] $targetUnit.Y) `
                        -Transform $targetTransform
                }
                $X = [int] $targetPoint.X
                $Y = [int] $targetPoint.Y
            }
            $safeX = if ($X -eq 0) { 1 } else { $X - 1 }
            $safePosition = (($Y -band 0xffff) -shl 16) -bor
                ($safeX -band 0xffff)
            $safeLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0200 `
                -LParam $safePosition `
                -MoveCursor `
                -Activate)
            if (-not ($safeLines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough hover reset failed: ' +
                    ($safeLines -join '; '))
            }
            Start-Sleep -Milliseconds 60
            if ($null -ne $Unit) {
                $postResetTransform = Get-LatestMapCursorTransform
                $postResetUnit = @(Get-LiveBattleUnitRoster | Where-Object {
                    [int] $_.Unit -eq [int] $Unit
                }) | Select-Object -First 1
                if ($null -eq $postResetTransform -or
                        $null -eq $postResetUnit) {
                    throw (('native map transform or live unit={0} ' +
                        'disappeared after hover reset') -f $Unit)
                }
                $postResetPoint = Convert-MapCellToClientPoint `
                    -X ([int] $postResetUnit.X) -Y ([int] $postResetUnit.Y) `
                    -Transform $postResetTransform
                $X = [int] $postResetPoint.X
                $Y = [int] $postResetPoint.Y
                # Moving the cursor to a one-pixel neighbour can make the
                # native camera re-center on a different active cell. If the
                # target has left the viewport, scroll it back before issuing
                # the final map move; masked negative coordinates are not a
                # valid client point and address an unrelated tile.
                $viewportTransform = $postResetTransform
                $viewportStalls = 0
                for ($viewportAttempt = 0;
                        $viewportAttempt -lt 16;
                        ++$viewportAttempt) {
                    $viewportUnit = @(Get-LiveBattleUnitRoster |
                        Where-Object {
                            [int] $_.Unit -eq [int] $Unit
                        }) | Select-Object -First 1
                    if ($null -eq $viewportTransform -or
                            $null -eq $viewportUnit) {
                        throw (('native map transform or live unit={0} ' +
                            'disappeared while scrolling it into view') -f
                            $Unit)
                    }
                    $viewportPoint = Convert-MapCellToClientPoint `
                        -X ([int] $viewportUnit.X) `
                        -Y ([int] $viewportUnit.Y) `
                        -Transform $viewportTransform
                    $safeLeft = $viewportTransform.ViewportLeft + 0x30
                    $safeTop = $viewportTransform.ViewportTop + 0x30
                    $safeRight = $viewportTransform.ViewportLeft +
                        $viewportTransform.ViewportWidth - 0x30
                    $safeBottom = $viewportTransform.ViewportTop +
                        $viewportTransform.ViewportHeight - 0x30
                    if ($viewportPoint.X -ge $safeLeft -and
                            $viewportPoint.X -le $safeRight -and
                            $viewportPoint.Y -ge $safeTop -and
                            $viewportPoint.Y -le $safeBottom) {
                        $X = [int] $viewportPoint.X
                        $Y = [int] $viewportPoint.Y
                        break
                    }
                    $viewportDirection = if ($viewportPoint.Y -lt $safeTop) {
                        'up'
                    } elseif ($viewportPoint.Y -gt $safeBottom) {
                        'down'
                    } elseif ($viewportPoint.X -lt $safeLeft) {
                        'left'
                    } else {
                        'right'
                    }
                    $scrollMoved = Invoke-PlaythroughViewportScroll `
                        -Direction $viewportDirection `
                        -HoldMilliseconds 250
                    Start-Sleep -Milliseconds 100
                    $viewportTransform = Get-LatestMapCursorTransform
                    if ($scrollMoved) {
                        $viewportStalls = 0
                    } else {
                        ++$viewportStalls
                        # The safe inset is preferred for stable hovering, but
                        # a unit at the map boundary can never satisfy it. Once
                        # the native camera reports no further origin change,
                        # accept a point that is still inside the real
                        # viewport instead of demanding impossible scrolling.
                        $viewportPointVisible =
                            $viewportPoint.X -ge $viewportTransform.ViewportLeft -and
                            $viewportPoint.X -lt ($viewportTransform.ViewportLeft +
                                $viewportTransform.ViewportWidth) -and
                            $viewportPoint.Y -ge $viewportTransform.ViewportTop -and
                            $viewportPoint.Y -lt ($viewportTransform.ViewportTop +
                                $viewportTransform.ViewportHeight)
                        if ($viewportPointVisible) {
                            $X = [int] $viewportPoint.X
                            $Y = [int] $viewportPoint.Y
                            break
                        }
                        if ($viewportStalls -ge 3) {
                            throw (('native viewport could not bring unit={0} ' +
                                'into view; direction={1}; point={2},{3}; ' +
                                'origin={4},{5}') -f
                                $Unit, $viewportDirection,
                                $viewportPoint.X, $viewportPoint.Y,
                                $viewportTransform.OriginX,
                                $viewportTransform.OriginY)
                        }
                    }
                }
                if ($X -lt $viewportTransform.ViewportLeft -or
                        $X -ge ($viewportTransform.ViewportLeft +
                            $viewportTransform.ViewportWidth) -or
                        $Y -lt $viewportTransform.ViewportTop -or
                        $Y -ge ($viewportTransform.ViewportTop +
                            $viewportTransform.ViewportHeight)) {
                    throw (('native viewport did not expose unit={0} at a ' +
                        'valid client point; point={1},{2}; origin={3},{4}') -f
                        $Unit, $X, $Y, $viewportTransform.OriginX,
                        $viewportTransform.OriginY)
                }
            }
            $position = (($Y -band 0xffff) -shl 16) -bor
                ($X -band 0xffff)
            $moveLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0200 `
                -LParam $position `
                -MoveCursor `
                -Activate)
            if (-not ($moveLines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough hover move failed: ' +
                    ($moveLines -join '; '))
            }
            Start-Sleep -Milliseconds 250
            $cursorTrace = [string] (Get-RuntimeTraceText)
            $cursorCandidates = [regex]::Matches(
                $cursorTrace,
                '(?m)^map-cursor-candidate=(?<x>\d+),(?<y>\d+)\r?$')
            if ($null -eq $Unit) {
                $cursorTargetMatched = $cursorCandidates.Count -gt 0
                break
            }
            $currentTargetUnit = @(Get-LiveBattleUnitRoster | Where-Object {
                [int] $_.Unit -eq [int] $Unit
            }) | Select-Object -First 1
            if ($null -ne $currentTargetUnit -and
                    $cursorCandidates.Count -gt 0) {
                $candidate = $cursorCandidates[
                    $cursorCandidates.Count - 1]
                if ([int] $candidate.Groups['x'].Value -eq
                        [int] $currentTargetUnit.X -and
                        [int] $candidate.Groups['y'].Value -eq
                            [int] $currentTargetUnit.Y) {
                    $cursorTargetMatched = $true
                    break
                }
            }
            $interruptTrace = [string] (Get-RuntimeTraceText)
            $interruptBegins = ([regex]::Matches(
                $interruptTrace, 'readable-dialog-box begin ')).Count
            $interruptEnds = ([regex]::Matches(
                $interruptTrace, 'readable-dialog-box end ')).Count
            if ($interruptBegins -gt $interruptEnds) { return $false }
            $pendingHoverBegin = $interruptTrace.LastIndexOf(
                'hover-wait phase=begin', [StringComparison]::Ordinal)
            $pendingHoverComplete = $interruptTrace.LastIndexOf(
                'hover-wait phase=complete', [StringComparison]::Ordinal)
            if ($pendingHoverBegin -gt $pendingHoverComplete) {
                $dialoguePoint = Get-LatestStoryClickPoint
                if ($null -eq $dialoguePoint) {
                    $dialoguePoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $dialoguePoint.X -Y $dialoguePoint.Y `
                    -RequireHoverCompletion
                return $false
            }
        }
        if (-not $cursorTargetMatched) {
            throw ('native map cursor did not hover unit={0} at mouse={1},{2}' -f
                $Unit, $X, $Y)
        }
        if ($null -eq $selectionPattern) {
            $script:playthroughMapHoverX = $X
            $script:playthroughMapHoverY = $Y
            $script:playthroughMapHoverUnit = $Unit
            return $true
        }
        $selectionDeadline = (Get-Date).AddSeconds(2)
        do {
            $selectionAfter = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) -Pattern $selectionPattern
            if ($selectionAfter -gt $selectionBefore) {
                $script:playthroughMapHoverX = $X
                $script:playthroughMapHoverY = $Y
                $script:playthroughMapHoverUnit = $Unit
                return $true
            }
            Start-Sleep -Milliseconds 20
        } while ((Get-Date) -lt $selectionDeadline)
        $interruptTrace = [string] (Get-RuntimeTraceText)
        $interruptBegins = ([regex]::Matches(
            $interruptTrace, 'readable-dialog-box begin ')).Count
        $interruptEnds = ([regex]::Matches(
            $interruptTrace, 'readable-dialog-box end ')).Count
        if ($interruptBegins -gt $interruptEnds) { return $false }
        # Re-entering selection for the unit that is already current does not
        # emit another battle-hover-selected record. The matched cursor cell
        # above is authoritative; accept the still-current native selection
        # instead of requiring a duplicate transition event.
        $latestHoverSelections = [regex]::Matches(
            $interruptTrace,
            '(?m)^battle-hover-selected unit=(?<unit>\d+)\r?$')
        if ($latestHoverSelections.Count -gt 0 -and
                [int] $latestHoverSelections[
                    $latestHoverSelections.Count - 1].Groups['unit'].Value -eq
                    [int] $Unit) {
            $script:playthroughMapHoverX = $X
            $script:playthroughMapHoverY = $Y
            $script:playthroughMapHoverUnit = $Unit
            return $true
        }
        throw ('native active round did not select hovered unit={0}' -f $Unit)
    }

    function Start-PlaythroughUnitAction {
        param(
            [Parameter(Mandatory = $true)] [int] $Unit,
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [ValidateRange(1, 8)] [int] $Attempts = 4,
            [switch] $SkipRoundReadyWait
        )
        # Re-entering target selection for an action that is already open is
        # not a new active-round entry. Waiting for `battle-active-round ready`
        # in that state can never succeed because that record is published
        # only after the action returns.
        $openActionDialog = Get-OpenReadableDialogDescriptor
        if (($null -ne $openActionDialog -and
                [int] $openActionDialog.Template -eq 0x0117 -and
                $openActionDialog.Window -ne 0) -or
                ((Get-GameWindows) -match
                    'id=1287 class=Button .* visible=True')) {
            return $false
        }
        if (-not $SkipRoundReadyWait) {
            # A completed unit action can hand control back through a native
            # action-restore hover wait before the next active-round ready
            # record is published. Acknowledge that wait first; otherwise the
            # round-ready poll below times out while the modal owns input.
            $pendingTail = [string] (Get-RuntimeTraceTailText)
            $pendingBegin = $pendingTail.LastIndexOf(
                'hover-wait phase=begin', [StringComparison]::Ordinal)
            $pendingComplete = $pendingTail.LastIndexOf(
                'hover-wait phase=complete', [StringComparison]::Ordinal)
            if ($pendingBegin -gt $pendingComplete) {
                $pendingPoint = Get-LatestStoryClickPoint
                if ($null -eq $pendingPoint) {
                    $pendingPoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $pendingPoint.X -Y $pendingPoint.Y `
                    -RequireHoverCompletion
                Start-Sleep -Milliseconds 100
            }
            if (-not (Wait-PlaythroughRoundReady)) {
                throw 'native active round did not become input-ready'
            }
        }
        $liveUnit = @(Get-LiveBattleUnitRoster | Where-Object {
            [int] $_.Unit -eq $Unit
        }) | Select-Object -First 1
        $unitTransform = Get-LatestMapCursorTransform
        if ($null -ne $liveUnit -and $null -ne $unitTransform) {
            for ($scrollAttempt = 0;
                    $scrollAttempt -lt 24;
                    ++$scrollAttempt) {
                $unitPoint = Convert-MapCellToClientPoint `
                    -X ([int] $liveUnit.X) -Y ([int] $liveUnit.Y) `
                    -Transform $unitTransform
                $safeLeft = $unitTransform.ViewportLeft + 0x30
                $safeTop = $unitTransform.ViewportTop + 0x30
                $safeRight = $unitTransform.ViewportLeft +
                    $unitTransform.ViewportWidth - 0x30
                $safeBottom = $unitTransform.ViewportTop +
                    $unitTransform.ViewportHeight - 0x30
                if ($unitPoint.X -ge $safeLeft -and
                        $unitPoint.X -le $safeRight -and
                        $unitPoint.Y -ge $safeTop -and
                        $unitPoint.Y -le $safeBottom) {
                    break
                }
                $unitDirection = if ($unitPoint.Y -lt $safeTop) {
                    'up'
                } elseif ($unitPoint.Y -gt $safeBottom) {
                    'down'
                } elseif ($unitPoint.X -lt $safeLeft) {
                    'left'
                } else {
                    'right'
                }
                $scrollMoved = Invoke-PlaythroughViewportScroll `
                    -Direction $unitDirection -HoldMilliseconds 20
                if (-not $scrollMoved) { break }
                Start-Sleep -Milliseconds 50
                $unitTransform = Get-LatestMapCursorTransform
                if ($null -eq $unitTransform) { break }
            }
            $unitPoint = Convert-MapCellToClientPoint `
                -X ([int] $liveUnit.X) -Y ([int] $liveUnit.Y) `
                -Transform $unitTransform
            $X = [int] $unitPoint.X
            $Y = [int] $unitPoint.Y
        }
        $beginPattern = '(?m)^battle-unit-action begin unit=' +
            [regex]::Escape([string] $Unit) + '\r?$'
        for ($attempt = 0; $attempt -lt $Attempts; ++$attempt) {
            if ((Get-GameWindows) -match
                    'id=1287 class=Button .* visible=True') {
                return $false
            }
            if (-not (Invoke-PlaythroughMapHover -X $X -Y $Y -Unit $Unit)) {
                return $null
            }
            if ($script:playthroughMapHoverUnit -eq $Unit) {
                $X = [int] $script:playthroughMapHoverX
                $Y = [int] $script:playthroughMapHoverY
            }
            $beginsBefore = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) -Pattern $beginPattern
            Invoke-PlaythroughMapClick -X $X -Y $Y
            if ($script:playthroughDialogInterrupted) {
                $script:playthroughDialogInterrupted = $false
                return $null
            }
            $deadline = (Get-Date).AddSeconds(5)
            do {
                Start-Sleep -Milliseconds 100
                $postClickTrace = Get-RuntimeTraceText
                $beginsAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $postClickTrace -Pattern $beginPattern
                if ($beginsAfter -gt $beginsBefore) {
                    # Opening an action can recenter the native map before the
                    # first target-selection mouse move. The range header is
                    # the selector's authoritative source cell, while the
                    # transform probe binds that cell to the new viewport.
                    Start-Sleep -Milliseconds 100
                    $actionTransform = Sync-PlaythroughTargetMapTransform
                    $actionRange = Get-PlaythroughNativeRangeMap -Unit $Unit
                    if ([int] $actionRange.Unit -ne $Unit) {
                        throw ('native range started for unit={0} while ' +
                            'activating unit={1}' -f $actionRange.Unit, $Unit)
                    }
                    $actionPoint = Convert-MapCellToClientPoint `
                        -X ([int] $actionRange.StartX) `
                        -Y ([int] $actionRange.StartY) `
                        -Transform $actionTransform
                    Write-Output (('playthrough action anchor: unit={0} ' +
                        'cell={1},{2} point={3},{4}') -f
                        $Unit, $actionRange.StartX, $actionRange.StartY,
                        $actionPoint.X, $actionPoint.Y)
                    return [pscustomobject] @{
                        Started = $true
                        Unit = $Unit
                        StartX = [int] $actionRange.StartX
                        StartY = [int] $actionRange.StartY
                        X = [int] $actionPoint.X
                        Y = [int] $actionPoint.Y
                        Transform = $actionTransform
                        NativeRange = $actionRange
                    }
                }
                if ((Get-GameWindows) -match
                        'id=1287 class=Button .* visible=True') {
                    return $false
                }
            } while ((Get-Date) -lt $deadline)
        }
        return $false
    }

    function Invoke-PlaythroughDestination {
        param(
            [Parameter(Mandatory = $true)] [int] $X,
            [Parameter(Mandatory = $true)] [int] $Y,
            [Parameter(Mandatory = $true)] [int] $Unit,
            [switch] $AllowSelfCell
        )
        $script:playthroughTargetSelectionEnded = $false
        $beforeTrace = Get-RuntimeTraceText
        $successBefore = Get-CumulativeTraceMatchCount -TraceText $beforeTrace `
            -Pattern 'selected-unit-action target-select result=1'
        $failureBefore = Get-CumulativeTraceMatchCount -TraceText $beforeTrace `
            -Pattern 'selected-unit-action target-select result=0'
        $targetCursorBefore = Get-CumulativeTraceMatchCount `
            -TraceText $beforeTrace `
            -Pattern 'action-target-cursor=(?<x>\d+),(?<y>\d+) available='
        $actionInputBefore = Get-CumulativeTraceMatchCount `
            -TraceText $beforeTrace -Pattern 'selected-unit-action input='
        $dialogBeginsBefore = Get-CumulativeTraceMatchCount `
            -TraceText $beforeTrace -Pattern 'readable-dialog-box begin ' `
            -Key 'readable-dialog-begin'
        $dialogEndsBefore = Get-CumulativeTraceMatchCount `
            -TraceText $beforeTrace -Pattern 'readable-dialog-box end ' `
            -Key 'readable-dialog-end'
        if ((Get-GameWindows) -match
                'id=1287 class=Button .* visible=True') {
            # The preceding target confirmation can finish after its polling
            # window but before this next candidate is attempted. The visible
            # native menu is authoritative evidence that movement succeeded.
            $script:playthroughActionMenuPending = $true
            return $true
        }
        # The native map-selection entry sends a synchronous left-button-up
        # reset before it begins polling. Waiting for a mouse trace from the
        # original activation click is unreliable: the readable mouse trace is
        # intentionally capped and can be many megabytes behind after a long
        # scenario. The native reset record itself is authoritative: once the
        # current action's map-selection entry has published `message-reset`
        # and an initial `first=0` state, no earlier click remains queued.
        $inputReadyDeadline = (Get-Date).AddSeconds(2)
        $selectionLoopReady = $false
        do {
            $inputReadyTrace = [string] (Get-RuntimeTraceTailText `
                -MaximumLength 2097152)
            $actionBeginAt = $inputReadyTrace.LastIndexOf(
                'battle-unit-action begin unit=',
                [StringComparison]::Ordinal)
            if ($actionBeginAt -ge 0 -and
                    $actionBeginAt -lt $inputReadyTrace.Length) {
                $actionWindow = $inputReadyTrace.Substring($actionBeginAt)
                $selectionEnterAt = $actionWindow.IndexOf(
                    'map-selection-enter', [StringComparison]::Ordinal)
                $messageResetAt = if ($selectionEnterAt -ge 0) {
                    $actionWindow.IndexOf(
                        'map-selection-step=message-reset',
                        $selectionEnterAt, [StringComparison]::Ordinal)
                } else {
                    -1
                }
                $initialSelectionStateAt = if ($messageResetAt -ge 0) {
                    $actionWindow.IndexOf(
                        'map-selection-state first=0 second=4294967295 ' +
                            'edge=0',
                        $messageResetAt, [StringComparison]::Ordinal)
                } else {
                    -1
                }
                if ($initialSelectionStateAt -ge 0) {
                    $selectionLoopReady = $true
                    break
                }
            }
            Start-Sleep -Milliseconds 20
        } while ((Get-Date) -lt $inputReadyDeadline)
        if (-not $selectionLoopReady) {
            throw ('native target selection did not finish resetting the ' +
                'activation click for unit={0}' -f $Unit)
        }
        # The release record is written by the native loop before its next
        # GetMessage call. Let that final transition complete without adding a
        # full destination timeout when the race does occur.
        Start-Sleep -Milliseconds 100
        $script:playthroughActionMenuPending = $false
        # The unit activation click has already entered the native target
        # selection loop. Confirm the destination with the down transition;
        # the recovered selected-action loop owns the matching release.
        Invoke-PlaythroughTargetDownOnly -X $X -Y $Y
        if ($script:playthroughDialogInterrupted) {
            $script:playthroughDialogInterrupted = $false
            return $null
        }
        $deadline = (Get-Date).AddSeconds(12)
        $menuWithoutTargetSince = $null
        do {
            Start-Sleep -Milliseconds 100
            $trace = Get-RuntimeTraceText
            $successAfter = Get-CumulativeTraceMatchCount -TraceText $trace `
                -Pattern 'selected-unit-action target-select result=1'
            $failureAfter = Get-CumulativeTraceMatchCount -TraceText $trace `
                -Pattern 'selected-unit-action target-select result=0'
            $actionInputAfter = Get-CumulativeTraceMatchCount `
                -TraceText $trace -Pattern 'selected-unit-action input='
            $dialogBeginsAfter = Get-CumulativeTraceMatchCount `
                -TraceText $trace -Pattern 'readable-dialog-box begin ' `
                -Key 'readable-dialog-begin'
            $dialogEndsAfter = Get-CumulativeTraceMatchCount `
                -TraceText $trace -Pattern 'readable-dialog-box end ' `
                -Key 'readable-dialog-end'
            $targetCursors = [regex]::Matches(
                $trace,
                'action-target-cursor=(?<x>\d+),(?<y>\d+) ' +
                'available=(?<available>\d+)(?: cell=(?<cell>\d+))?')
            if ($targetCursors.Count -gt $targetCursorBefore) {
                $latestTargetCursor =
                    $targetCursors[$targetCursors.Count - 1]
                $targetAvailable = [int] $latestTargetCursor.Groups[
                    'available'].Value
                $targetCell = if ($latestTargetCursor.Groups[
                        'cell'].Success) {
                    [int] $latestTargetCursor.Groups['cell'].Value
                } else {
                    255
                }
                # The native target selector leaves the loop without a
                # selected-unit-action result for impassable terrain. Treat
                # that as a rejected candidate so the acceptance driver can
                # try the next spatially valid destination.
                if ((-not $AllowSelfCell -and $targetAvailable -eq 0) -or
                        ($targetAvailable -ne 0 -and $targetCell -eq 255)) {
                    # The native selector remains open after rejecting an
                    # occupied or impassable cell, allowing the player to
                    # choose another destination. Do not claim the selector
                    # ended here: the caller will try the next legal cell, or
                    # will observe the real action-end marker if it did close.
                    $script:playthroughTargetSelectionEnded = $false
                    return $false
                }
            }
            if ($successAfter -gt $successBefore) {
                $windows = Get-GameWindows
                $destinationDialogHandle = if (
                        [string]::IsNullOrWhiteSpace($windows)) {
                    0
                } else {
                    Get-VisibleUnitInformationDialogHandle `
                        -Windows $windows
                }
                if ($destinationDialogHandle -ne 0) {
                    # A target-select success marker can be emitted while the
                    # click selected an occupied cell and raised its native
                    # unit-information dialog. That is not a movement success.
                    return $false
                }
                $openActionDialog = Get-OpenReadableDialogDescriptor
                $actionMenuVisible =
                    $windows -match 'id=1287 class=Button .* visible=True' -or
                    ($null -ne $openActionDialog -and
                        $openActionDialog.Template -eq 0x0117 -and
                        $openActionDialog.Window -ne 0)
                if ($actionMenuVisible) {
                    $script:playthroughActionMenuPending = $true
                    return $true
                }
                if ($actionInputAfter -gt $actionInputBefore -and
                        $windows -notmatch
                            'id=1287 class=Button .* visible=True') {
                    throw (('target selection for unit={0} at {1},{2} ' +
                        'completed, but the native action menu was consumed ' +
                        'before the acceptance driver could select an action') -f
                        $Unit, $X, $Y)
                }
            }
            if ($dialogBeginsAfter -gt $dialogBeginsBefore -and
                    $dialogEndsAfter -gt $dialogEndsBefore -and
                    (Get-GameWindows) -notmatch
                        'id=1287 class=Button .* visible=True') {
                # Native resource 0x117 opened and returned before publishing
                # its action controls. This is a definitive rejected probe, not
                # a reason to spend the full destination timeout on the same
                # cell. The next candidate can be tested immediately.
                return $false
            }
            if ((Get-GameWindows) -match
                    'id=1287 class=Button .* visible=True' -and
                    $successAfter -eq $successBefore) {
                # The native action window can appear one frame before its
                # stderr target-select record becomes visible to this process.
                # Allow that publication boundary to settle before treating
                # the ordering as a real failure.
                if ($null -eq $menuWithoutTargetSince) {
                    $menuWithoutTargetSince = Get-Date
                } elseif (((Get-Date) - $menuWithoutTargetSince).
                        TotalSeconds -ge 1) {
                    throw ('unit action menu opened before target selection ' +
                        'for unit={0} destination={1},{2}' -f
                        $Unit, $X, $Y)
                }
            } else {
                $menuWithoutTargetSince = $null
            }
            if ($failureAfter -gt $failureBefore) {
                # result=0 is the native selector's definitive exit after an
                # unavailable destination. Any following click belongs to the
                # restored map loop, not to this target selection.
                $script:playthroughTargetSelectionEnded = $true
                return $false
            }
        } while ((Get-Date) -lt $deadline)
        # Some valid sprites translate to cells outside the currently exposed
        # target-selection trace even though the native loop remains active.
        # Treat an observation timeout as a rejected candidate, matching the
        # explicit unavailable-cell result, so another destination (or the
        # guaranteed current-cell confirmation path) can be attempted.
        return $false
    }

    function Get-PlaythroughNativeRangeMap {
        param([Parameter(Mandatory = $true)] [int] $Unit)
        Update-PlaythroughKnownWalkableCells
        $rangePattern = '(?m)^range-map unit=(?<unit>\d+) start=(?<x>\d+),' +
            '(?<y>\d+) budget=(?<budget>\d+) cells=(?<cells>[^\r\n]*)\r?$'
        $actionPattern = '(?m)^battle-unit-action begin unit={0} ' -f $Unit
        $deadline = (Get-Date).AddSeconds(2)
        $rangeMatch = $null
        do {
            $trace = [string] (Get-RuntimeTraceTailText `
                -MaximumLength 1048576)
            $actionMatches = [regex]::Matches($trace, $actionPattern)
            $actionAt = if ($actionMatches.Count -gt 0) {
                $actionMatches[$actionMatches.Count - 1].Index
            } else {
                -1
            }
            # A unit may have opened target selection in an earlier round.
            # Only the range published after the current action-begin record
            # belongs to the camera transform returned by Sync above.
            $rangeMatches = @([regex]::Matches($trace, $rangePattern) |
                Where-Object {
                    [int] $_.Groups['unit'].Value -eq $Unit -and
                        ($actionAt -lt 0 -or $_.Index -gt $actionAt)
                })
            if ($rangeMatches.Count -gt 0) {
                $rangeMatch = $rangeMatches[$rangeMatches.Count - 1]
                break
            }
            Start-Sleep -Milliseconds 25
        } while ((Get-Date) -lt $deadline)
        if ($null -eq $rangeMatch) {
            throw ('native target selection for unit={0} did not publish a ' +
                'range after its current action began' -f $Unit)
        }
        $cells = @()
        foreach ($cellText in ($rangeMatch.Groups['cells'].Value -split ';')) {
            if ($cellText -match '^(?<x>\d+),(?<y>\d+),(?<cost>\d+)$') {
                $cells += [pscustomobject] @{
                    X = [int] $Matches['x']
                    Y = [int] $Matches['y']
                    Cost = [int] $Matches['cost']
                }
            }
        }
        return [pscustomobject] @{
            Unit = $Unit
            StartX = [int] $rangeMatch.Groups['x'].Value
            StartY = [int] $rangeMatch.Groups['y'].Value
            Budget = [int] $rangeMatch.Groups['budget'].Value
            Cells = $cells
        }
    }

    function Update-PlaythroughKnownWalkableCells {
        $trace = [string] (Get-RuntimeTraceText)
        if ($script:playthroughWalkableCells.Length -eq 0 -or
                $script:playthroughWalkableTraceLength -gt
                    $trace.Length) {
            $script:playthroughWalkableCells = @{}
            $script:playthroughWalkableTraceLength = 0
        }
        $overlap = 65536
        $start = [Math]::Max(
            0, $script:playthroughWalkableTraceLength - $overlap)
        if ($start -ge $trace.Length) { return }
        $chunk = $trace.Substring($start)
        foreach ($rangeMatch in [regex]::Matches(
                $chunk,
                '(?m)^range-map unit=\d+ start=(?<sx>\d+),(?<sy>\d+) ' +
                    'budget=\d+ cells=(?<cells>[^\r\n]*)\r?$')) {
            $script:playthroughWalkableCells[
                ('{0},{1}' -f $rangeMatch.Groups['sx'].Value,
                    $rangeMatch.Groups['sy'].Value)] = $true
            foreach ($cellText in ($rangeMatch.Groups['cells'].Value -split ';')) {
                if ($cellText -match '^(?<x>\d+),(?<y>\d+),\d+$') {
                    $script:playthroughWalkableCells[
                        ('{0},{1}' -f $Matches['x'], $Matches['y'])] = $true
                }
            }
        }
        $script:playthroughWalkableTraceLength = $trace.Length
    }

    function Get-PlaythroughWalkableDistanceMap {
        param(
            [Parameter(Mandatory = $true)] [int] $TargetX,
            [Parameter(Mandatory = $true)] [int] $TargetY
        )
        Update-PlaythroughKnownWalkableCells
        $walkable = $script:playthroughWalkableCells
        $queue = New-Object 'System.Collections.Generic.Queue[string]'
        $distances = @{}
        $targetKey = '{0},{1}' -f $TargetX, $TargetY
        if ($walkable.ContainsKey($targetKey)) {
            $distances[$targetKey] = 0
            $queue.Enqueue($targetKey)
        } else {
            foreach ($delta in @(
                    @(1, 0), @(-1, 0), @(0, 1), @(0, -1))) {
                $key = '{0},{1}' -f ($TargetX + $delta[0]),
                    ($TargetY + $delta[1])
                if ($walkable.ContainsKey($key) -and
                        -not $distances.ContainsKey($key)) {
                    $distances[$key] = 1
                    $queue.Enqueue($key)
                }
            }
        }
        while ($queue.Count -gt 0) {
            $key = $queue.Dequeue()
            $parts = $key.Split(',')
            $x = [int] $parts[0]
            $y = [int] $parts[1]
            $nextDistance = [int] $distances[$key] + 1
            foreach ($delta in @(
                    @(1, 0), @(-1, 0), @(0, 1), @(0, -1))) {
                $neighbor = '{0},{1}' -f ($x + $delta[0]),
                    ($y + $delta[1])
                if ($walkable.ContainsKey($neighbor) -and
                        -not $distances.ContainsKey($neighbor)) {
                    $distances[$neighbor] = $nextDistance
                    $queue.Enqueue($neighbor)
                }
            }
        }
        return $distances
    }

    function Get-PlaythroughTerrainRouteDistanceMap {
        param(
            [Parameter(Mandatory = $true)] [int] $Unit,
            [Parameter(Mandatory = $true)] [int] $TargetX,
            [Parameter(Mandatory = $true)] [int] $TargetY,
            [Parameter(Mandatory = $true)] [int] $Budget,
            [Parameter(Mandatory = $true)] $NativeRange,
            [hashtable] $OccupiedCells = @{},
            [hashtable] $BlockingCells = @{}
        )
        # The observed range is only one turn. A distant objective requires
        # choosing a frontier cell that makes progress along terrain the
        # native unit can actually enter on a future turn. Read the same live
        # tile table and class-cost row used by native range propagation; do
        # not infer walkability from rendered sprites or screen distance.
        $process = Get-Process -Id $gameProcessId -ErrorAction Stop
        $module = $process.Modules | Where-Object {
            $_.ModuleName -ieq [IO.Path]::GetFileName($process.Path)
        } | Select-Object -First 1
        if ($null -eq $module) {
            throw ('game executable module is unavailable for pid {0}' -f
                $gameProcessId)
        }
        $handle = [CaoCaoAcceptanceMemory]::OpenProcess(
            0x0010, $false, $gameProcessId)
        if ($handle -eq [IntPtr]::Zero) {
            throw ('OpenProcess failed for pid {0}: {1}' -f
                $gameProcessId,
                [Runtime.InteropServices.Marshal]::GetLastWin32Error())
        }
        try {
            $moduleBase = $module.BaseAddress.ToInt64()
            $dimensions = New-Object byte[] 2
            $dimensionsRead = [UIntPtr]::Zero
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] ($moduleBase + 0x0B422C),
                    $dimensions, [UIntPtr]::new(2),
                    [ref] $dimensionsRead)) {
                throw ('ReadProcessMemory failed for terrain dimensions: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }
            $width = [int] $dimensions[0]
            $height = [int] $dimensions[1]
            if ($width -le 0 -or $height -le 0) {
                throw ('native terrain dimensions are invalid: {0}x{1}' -f
                    $width, $height)
            }

            $baseBytes = New-Object byte[] 4
            $baseRead = [UIntPtr]::Zero
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] ($moduleBase + 0x0AEB44),
                    $baseBytes, [UIntPtr]::new(4), [ref] $baseRead)) {
                throw ('ReadProcessMemory failed for terrain container: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }
            $mapBase = [BitConverter]::ToUInt32($baseBytes, 0)
            if ($mapBase -eq 0) {
                throw 'native terrain container has a null payload pointer'
            }
            $cellCount = $width * $height
            $tiles = New-Object byte[] $cellCount
            $tilesRead = [UIntPtr]::Zero
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] ($mapBase + 0x0640), $tiles,
                    [UIntPtr]::new($cellCount), [ref] $tilesRead)) {
                throw ('ReadProcessMemory failed for terrain tiles: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }

            $actionBytes = New-Object byte[] 4
            $actionRead = [UIntPtr]::Zero
            $unitAddress = $moduleBase + 0x0B2C50 + $Unit * 0x24
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] $unitAddress, $actionBytes,
                    [UIntPtr]::new($actionBytes.Length), [ref] $actionRead)) {
                throw ('ReadProcessMemory failed for unit action identity: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }
            # action_movement_cost receives the unit record and derives its
            # class from the record table selected by the unit's first dword.
            # Unit byte +0x0C is the configuration class and is not the terrain
            # cost row. Using it made the multi-turn route treat the southern
            # gate as impassable and repeatedly stop at the northern edge.
            $actionIndex = [BitConverter]::ToUInt32($actionBytes, 0)
            $actionStateBytes = New-Object byte[] 1
            $actionStateRead = [UIntPtr]::Zero
            $actionStateAddress = $moduleBase + 0x0A1B68 +
                $actionIndex * 0x48 + 0x2B
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] $actionStateAddress, $actionStateBytes,
                    [UIntPtr]::new(1), [ref] $actionStateRead)) {
                throw ('ReadProcessMemory failed for action class state: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }
            $classState = [int] $actionStateBytes[0]
            # action_record_class returns action-record byte +0x2B directly
            # and action_movement_cost indexes the 0x3C-byte terrain row with
            # that exact byte. An earlier class/3 remap read row zero for
            # infantry and treated the southern city wall as open ground.
            $terrainClass = $classState
            if ($terrainClass -ge 0x1B) { return @{} }
            $costRow = New-Object byte[] 0x3C
            $costRead = [UIntPtr]::Zero
            $costAddress = $moduleBase + 0x0AE4E0 + $terrainClass * 0x3C
            if (-not [CaoCaoAcceptanceMemory]::ReadProcessMemory(
                    $handle, [IntPtr] $costAddress, $costRow,
                    [UIntPtr]::new($costRow.Length), [ref] $costRead)) {
                throw ('ReadProcessMemory failed for class costs: ' +
                    $([Runtime.InteropServices.Marshal]::GetLastWin32Error()))
            }
            # action_movement_cost indexes class rows at +0x1E, not at the
            # row base. Reading costRow[tile] directly treated the southern
            # wall tile as walkable and hid the occupied gate cells from the
            # multi-turn route.
            $classCostOffset = 0x1E

            # Some action records carry marker 0x22, which replaces every
            # defined terrain cost with one in action_movement_cost. The live
            # native range exposes that effective cost. Detect it from a cell
            # whose path cost equals its Manhattan step count even though the
            # class table gives it a higher cost; then use the same effective
            # step cost for the multi-turn terrain route.
            $movementCostIsUnit = $false
            foreach ($cell in @($NativeRange.Cells)) {
                if ($cell.X -lt 0 -or $cell.X -ge $width -or
                        $cell.Y -lt 0 -or $cell.Y -ge $height) {
                    continue
                }
                $tile = [int] $tiles[$cell.X + $cell.Y * $width]
                $costIndex = $tile + $classCostOffset
                if ($costIndex -lt 0 -or $costIndex -ge $costRow.Length) {
                    continue
                }
                $classCost = [int] $costRow[$costIndex]
                $steps = [Math]::Abs($cell.X - $NativeRange.StartX) +
                    [Math]::Abs($cell.Y - $NativeRange.StartY)
                if ($classCost -gt 1 -and $classCost -ne 0xFF -and
                        [int] $cell.Cost -eq $steps) {
                    $movementCostIsUnit = $true
                    break
                }
            }

            $passable = New-Object bool[] $cellCount
            for ($index = 0; $index -lt $cellCount; ++$index) {
                $tile = [int] $tiles[$index]
                $costIndex = $tile + $classCostOffset
                $effectiveCost = 0xFF
                if ($costIndex -ge 0 -and $costIndex -lt $costRow.Length -and
                        [int] $costRow[$costIndex] -ne 0xFF) {
                    if ($movementCostIsUnit) {
                        $effectiveCost = 1
                    } elseif ([int] $costRow[$costIndex] -le $Budget) {
                        $effectiveCost = [int] $costRow[$costIndex]
                    }
                }
                $passable[$index] = $effectiveCost -ne 0xFF
            }

            $distance = New-Object int[] $cellCount
            $visited = New-Object bool[] $cellCount
            for ($index = 0; $index -lt $cellCount; ++$index) {
                $distance[$index] = [int]::MaxValue
            }
            $sources = @()
            if ($TargetX -ge 0 -and $TargetX -lt $width -and
                    $TargetY -ge 0 -and $TargetY -lt $height) {
                $sources += $TargetX + $TargetY * $width
            }
            foreach ($delta in @(@(1, 0), @(-1, 0), @(0, 1), @(0, -1))) {
                $sourceX = $TargetX + $delta[0]
                $sourceY = $TargetY + $delta[1]
                if ($sourceX -ge 0 -and $sourceX -lt $width -and
                        $sourceY -ge 0 -and $sourceY -lt $height) {
                    $sources += $sourceX + $sourceY * $width
                }
            }
            foreach ($source in $sources) {
                $distance[$source] = 0
            }

            for ($step = 0; $step -lt $cellCount; ++$step) {
                $current = -1
                $currentDistance = [int]::MaxValue
                for ($index = 0; $index -lt $cellCount; ++$index) {
                    if (-not $visited[$index] -and
                            $distance[$index] -lt $currentDistance) {
                        $current = $index
                        $currentDistance = $distance[$index]
                    }
                }
                if ($current -lt 0) { break }
                $visited[$current] = $true
                $currentX = $current % $width
                $currentY = [int] [Math]::Floor($current / $width)
                $entryCost = if ($movementCostIsUnit) { 1 } else {
                    [int] $costRow[
                        ([int] $tiles[$current]) + $classCostOffset]
                }
                foreach ($delta in @(
                        @(1, 0), @(-1, 0), @(0, 1), @(0, -1))) {
                    $nextX = $currentX + $delta[0]
                    $nextY = $currentY + $delta[1]
                    if ($nextX -lt 0 -or $nextX -ge $width -or
                            $nextY -lt 0 -or $nextY -ge $height) {
                        continue
                    }
                    $next = $nextX + $nextY * $width
                    if ($visited[$next] -or -not $passable[$next] -or
                            -not $passable[$current]) {
                        continue
                    }
                    # The native movement selector permits paths through
                    # same-side records. This map is only a navigation
                    # heuristic; the actual range cells and destination filter
                    # remain authoritative about what can be entered. Charging
                    # a multi-cell occupancy penalty made a unit behind one
                    # friendly blocker look as though it needed a long detour,
                    # so it repeatedly confirmed its current cell instead of
                    # stepping around to an open adjacent attack cell.
                    # Occupancy must not distort the multi-turn terrain
                    # route. Charging even a small per-cell penalty made a
                    # dense palace guard line look more expensive than
                    # walking sideways, so units circled outside the gate
                    # instead of advancing toward the objective. The native
                    # range cells and live occupied-cell filter still decide
                    # which destination can actually be entered this turn.
                    $blockingPenalty = 0
                    $candidate = $currentDistance + $entryCost +
                        $blockingPenalty
                    if ($candidate -lt $distance[$next]) {
                        $distance[$next] = $candidate
                    }
                }
            }

            $distances = @{}
            for ($index = 0; $index -lt $cellCount; ++$index) {
                if (-not $passable[$index] -or
                        $distance[$index] -eq [int]::MaxValue) {
                    continue
                }
                $distances[('{0},{1}' -f ($index % $width),
                    [int] [Math]::Floor($index / $width))] =
                        [int] $distance[$index]
            }
            return $distances
        } finally {
            [void] [CaoCaoAcceptanceMemory]::CloseHandle($handle)
        }
    }

    function Get-PlaythroughMoveDestinations {
        param(
            [Parameter(Mandatory = $true)] [hashtable] $Positions,
            [Parameter(Mandatory = $true)] $UnitPosition,
            [Parameter(Mandatory = $true)] $TargetPosition,
            [Parameter(Mandatory = $true)] [int] $TargetCellX,
            [Parameter(Mandatory = $true)] [int] $TargetCellY,
            [Parameter(Mandatory = $true)] [int] $ClientWidth,
            [Parameter(Mandatory = $true)] [int] $ClientHeight,
            $NativeRange = $null,
            $MapTransform = $null,
            [hashtable] $OccupiedCells = @{},
            [hashtable] $BlockingCells = @{}
        )
        $destinations = @()
        $currentDestination = $null
        $currentRouteDistance = [int]::MaxValue
        # Clicking inside the map edge band intentionally scrolls the camera.
        # Acceptance destinations stay outside that band so native target
        # coordinates still refer to the cell selected in this camera frame.
        $safeMargin = 0x60
        $viewportTop = 0x38
        $safeTop = $viewportTop + $safeMargin
        if ($null -ne $NativeRange) {
            $walkableDistances = Get-PlaythroughWalkableDistanceMap `
                -TargetX $TargetCellX -TargetY $TargetCellY
            $terrainDistances = Get-PlaythroughTerrainRouteDistanceMap `
                -Unit $NativeRange.Unit -TargetX $TargetCellX `
                -TargetY $TargetCellY -Budget $NativeRange.Budget `
                -NativeRange $NativeRange -OccupiedCells $OccupiedCells `
                -BlockingCells $BlockingCells
            foreach ($cell in $NativeRange.Cells) {
                $cellKey = '{0},{1}' -f $cell.X, $cell.Y
                $routeDistance = if ($terrainDistances.ContainsKey($cellKey)) {
                    [int] $terrainDistances[$cellKey]
                } else {
                    [int]::MaxValue
                }
                if ($cell.X -eq $NativeRange.StartX -and
                        $cell.Y -eq $NativeRange.StartY) {
                    # A turn can end at the current cell after selecting it in
                    # the native movement menu. This is required when the
                    # current cell is already this turn's closest reachable
                    # point on the multi-turn terrain route. Choosing a less
                    # optimal neighbour instead made the acceptance driver
                    # oscillate between two frontier cells forever.
                    $currentRouteDistance = $routeDistance
                    $currentPoint = if ($null -ne $MapTransform) {
                        Convert-MapCellToClientPoint `
                            -X ([int] $cell.X) -Y ([int] $cell.Y) `
                            -Transform $MapTransform
                    } else {
                        [pscustomobject] @{
                            X = [int] $UnitPosition.X
                            Y = [int] $UnitPosition.Y
                        }
                    }
                    if ($currentPoint.X -ge $safeMargin -and
                            $currentPoint.Y -ge $safeTop -and
                            $currentPoint.X -lt ($ClientWidth - $safeMargin) -and
                            $currentPoint.Y -lt ($ClientHeight - $safeMargin)) {
                        $currentDestination = [pscustomobject] @{
                            X = [int] $currentPoint.X
                            Y = [int] $currentPoint.Y
                            CellX = [int] $cell.X
                            CellY = [int] $cell.Y
                            Priority = 0
                            PathDistance = 0
                            RouteDistance = $routeDistance
                            Score =
                                [Math]::Abs($currentPoint.X - $TargetPosition.X) +
                                    [Math]::Abs($currentPoint.Y - $TargetPosition.Y)
                            IsCurrentCell = $true
                        }
                    }
                    continue
                }
                # Range propagation permits a path through same-side records,
                # but a destination occupied by another unit is not a legal
                # movement commit. Use the live logical roster rather than a
                # viewport-culled render block that can briefly be stale.
                if ($OccupiedCells.ContainsKey($cellKey)) { continue }
                if ($null -ne $MapTransform) {
                    $cellPoint = Convert-MapCellToClientPoint `
                        -X ([int] $cell.X) -Y ([int] $cell.Y) `
                        -Transform $MapTransform
                    $x = [int] $cellPoint.X
                    $y = [int] $cellPoint.Y
                } else {
                    $x = [int] $UnitPosition.X +
                        ([int] $cell.X - [int] $NativeRange.StartX) * 0x30
                    $y = [int] $UnitPosition.Y +
                        ([int] $cell.Y - [int] $NativeRange.StartY) * 0x30
                }
                if ($x -lt $safeMargin -or $y -lt $safeTop -or
                        $x -ge ($ClientWidth - $safeMargin) -or
                        $y -ge ($ClientHeight - $safeMargin)) {
                    continue
                }
                $pathDistance = if ($walkableDistances.ContainsKey($cellKey)) {
                    [int] $walkableDistances[$cellKey]
                } else {
                    [int]::MaxValue
                }
                $destinations += [pscustomobject] @{
                    X = [int] $x
                    Y = [int] $y
                    CellX = [int] $cell.X
                    CellY = [int] $cell.Y
                    Priority = [int] $cell.Cost
                    PathDistance = $pathDistance
                    RouteDistance = $routeDistance
                    Score =
                        [Math]::Abs($x - $TargetPosition.X) +
                        [Math]::Abs($y - $TargetPosition.Y)
                    IsCurrentCell = $false
                }
            }
            if ($destinations.Count -gt 0) {
                if ($null -eq $currentDestination) { return @() }
                # Keep waiting on the current cell in the same candidate set.
                # Excluding it whenever any neighbour was available forced the
                # driver to spend a whole turn moving away from the best route
                # and then move back on the next round. That produced the
                # observed 14,7 <-> 16,7 oscillation. A strictly better route
                # still sorts first. When a real move has the same terrain
                # route cost, explore it instead of stalling on the current
                # cell; otherwise a flat corridor never becomes a usable
                # multi-turn route. The previous map cell is penalized so the
                # driver cannot immediately undo that exploration.
                $destinations += $currentDestination
                $previousMapCellKey = if (
                        $script:playthroughLastMapCellByUnit.ContainsKey(
                            [int] $NativeRange.Unit)) {
                    [string] $script:playthroughLastMapCellByUnit[
                        [int] $NativeRange.Unit]
                } else {
                    ''
                }
                foreach ($candidateDestination in $destinations) {
                    $candidateMapCellKey = '{0},{1}' -f
                        $candidateDestination.CellX,
                        $candidateDestination.CellY
                    Add-Member -InputObject $candidateDestination `
                        -NotePropertyName BacktrackPenalty `
                        -NotePropertyValue $(if (
                            -not [string]::IsNullOrEmpty(
                                $previousMapCellKey) -and
                            $candidateMapCellKey -eq $previousMapCellKey) {
                            1
                        } else {
                            0
                        })
                    Add-Member -InputObject $candidateDestination `
                        -NotePropertyName StallPenalty `
                        -NotePropertyValue $(if (
                            $candidateDestination.IsCurrentCell) {
                            0
                        } else {
                            0
                        })
                    $navigationKey = '{0}:{1},{2}' -f
                        [int] $NativeRange.Unit,
                        [int] $candidateDestination.CellX,
                        [int] $candidateDestination.CellY
                    $navigationVisits = if (
                        $script:playthroughNavigationVisitedCells.
                            ContainsKey($navigationKey)) {
                        [int] $script:playthroughNavigationVisitedCells[
                            $navigationKey]
                    } else {
                        0
                    }
                    if ($candidateDestination.IsCurrentCell) {
                        $navigationVisits = [Math]::Min(
                            $navigationVisits + 1, 8)
                        $script:playthroughNavigationVisitedCells[
                            $navigationKey] = $navigationVisits
                    }
                    Add-Member -InputObject $candidateDestination `
                        -NotePropertyName VisitPenalty `
                        -NotePropertyValue $(if (
                            $candidateDestination.IsCurrentCell) {
                            # Staying on the best reachable terrain-route cell
                            # is progress while the next row is blocked. A
                            # current-cell penalty made units step sideways or
                            # backwards to a strictly worse route distance.
                            0
                        } else {
                            [Math]::Min($navigationVisits, 4)
                        })
                }
                return @($destinations |
                    Sort-Object X, Y -Unique |
                    Sort-Object @{ Expression = {
                            if ([int] $_.RouteDistance -eq
                                    [int]::MaxValue) {
                                [int]::MaxValue
                            } else {
                                [int] $_.RouteDistance +
                                    [int] $_.StallPenalty +
                                    [int] $_.VisitPenalty
                            }
                        } }, StallPenalty, BacktrackPenalty,
                        RouteDistance,
                        @{ Expression = {
                            if ($null -ne $_.PSObject.Properties[
                                    'IsCurrentCell']) {
                                [int] [bool] $_.IsCurrentCell
                            } else { 0 }
                        } },
                        PathDistance, Score, Priority, X, Y |
                    Select-Object -First 96)
            }
            if ($null -ne $currentDestination -and
                    $currentRouteDistance -lt [int]::MaxValue) {
                $destinations += $currentDestination
                return @($destinations |
                    Sort-Object X, Y -Unique |
                    Sort-Object RouteDistance, PathDistance, Score, Priority, X, Y |
                    Select-Object -First 96)
            }
            # Current native range is authoritative. Falling through to the
            # blind +/-8-cell sampler used before range tracing existed makes
            # the driver click cells outside the cost map whenever occupied
            # cells fill the filtered list, which is exactly how rejected
            # cells and cross-wall probes entered the acceptance run.
            return @()
        }
        foreach ($destination in @(
            [pscustomobject] @{
                X = $TargetPosition.X
                Y = $TargetPosition.Y - 0x30
            },
            [pscustomobject] @{
                X = $TargetPosition.X + 0x30
                Y = $TargetPosition.Y
            },
            [pscustomobject] @{
                X = $TargetPosition.X
                Y = $TargetPosition.Y + 0x30
            },
            [pscustomobject] @{
                X = $TargetPosition.X - 0x30
                Y = $TargetPosition.Y
            })) {
            if ($destination.X -lt $safeMargin -or
                    $destination.Y -lt $safeTop -or
                    $destination.X -ge ($ClientWidth - $safeMargin) -or
                    $destination.Y -ge ($ClientHeight - $safeMargin)) {
                continue
            }
            $occupied = $false
            foreach ($occupiedPosition in $Positions.Values) {
                if ($occupiedPosition.X -eq $destination.X -and
                        $occupiedPosition.Y -eq $destination.Y) {
                    $occupied = $true
                    break
                }
            }
            if ($destination.X -eq $UnitPosition.X -and
                    $destination.Y -eq $UnitPosition.Y) {
                continue
            }
            if (-not $occupied) {
                $destinations += [pscustomobject] @{
                    X = [int] $destination.X
                    Y = [int] $destination.Y
                    # Target progress is the objective. A cheaper nearby cell
                    # must not win over a farther cell when the nearby choice
                    # moves away from the enemy; doing that made the driver
                    # oscillate between two rows until the native limit.
                    Priority = [Math]::Max(
                        1,
                        [int] (([Math]::Abs(
                            $destination.X - $UnitPosition.X) +
                            [Math]::Abs(
                                $destination.Y - $UnitPosition.Y)) / 0x30))
                    Score =
                        [Math]::Abs($destination.X - $TargetPosition.X) +
                        [Math]::Abs($destination.Y - $TargetPosition.Y)
                    RouteDistance = [int]::MaxValue
                }
            }
        }

        # When the enemy is beyond one move, sample cells inside the largest
        # current-stage movement budget and let the native selector reject any
        # terrain or path that is not actually reachable.
        foreach ($dx in -8..8) {
            foreach ($dy in -8..8) {
                if (($dx -eq 0 -and $dy -eq 0) -or
                        ([Math]::Abs($dx) + [Math]::Abs($dy)) -gt 8) {
                    continue
                }
                $x = $UnitPosition.X + $dx * 0x30
                $y = $UnitPosition.Y + $dy * 0x30
                if ($x -lt $safeMargin -or $y -lt $safeTop -or
                        $x -ge ($ClientWidth - $safeMargin) -or
                        $y -ge ($ClientHeight - $safeMargin)) {
                    continue
                }
                $occupied = $false
                foreach ($occupiedPosition in $Positions.Values) {
                    if ($occupiedPosition.X -eq $x -and
                            $occupiedPosition.Y -eq $y) {
                        $occupied = $true
                        break
                    }
                }
                if ($x -eq $UnitPosition.X -and
                        $y -eq $UnitPosition.Y) {
                    continue
                }
                if (-not $occupied) {
                    $destinations += [pscustomobject] @{
                        X = [int] $x
                        Y = [int] $y
                        Priority = [Math]::Abs($dx) + [Math]::Abs($dy)
                        Score =
                            [Math]::Abs($x - $TargetPosition.X) +
                            [Math]::Abs($y - $TargetPosition.Y)
                        RouteDistance = [int]::MaxValue
                    }
                }
            }
        }
        # Deduplicate by coordinates, not by distance score. Using Score alone
        # discards most cells at the same distance and can leave a completely
        # valid movement range with only invalid probes.
        return @($destinations |
            Sort-Object X, Y -Unique |
            Sort-Object Score, Priority, X, Y |
            Select-Object -First 96)
    }

    function Invoke-PlaythroughWaitAction {
        $entryTrace = [string] (Get-RuntimeTraceText)
        $beforeEnd = Get-CumulativeTraceMatchCount `
            -TraceText $entryTrace `
            -Pattern 'battle-unit-action end unit=' `
            -Key 'battle-unit-action-end'
        # The menu can open and close between two acceptance-driver polls when
        # the native action completes immediately. Poll the durable action-end
        # trace alongside the window snapshot so that lifecycle event is a
        # valid success, without treating an unexplained missing menu as one.
        $deadline = (Get-Date).AddSeconds(3)
        $nextWindowCheck = Get-Date
        $actionDialogHandle = [UInt64] 0
        do {
            $openDialog = Get-OpenReadableDialogDescriptor
            if ($null -ne $openDialog -and
                    $openDialog.Template -eq 0x0117 -and
                    $openDialog.Window -ne 0) {
                $actionDialogHandle = [UInt64] $openDialog.Window
                break
            }
            $afterEnd = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) `
                -Pattern 'battle-unit-action end unit=' `
                -Key 'battle-unit-action-end'
            if ($afterEnd -gt $beforeEnd) { return $true }
            if ((Get-Date) -ge $nextWindowCheck) {
                $visibleHandle = Get-VisibleNativeDialogHandleForControl `
                    -Windows (Get-GameWindows) -ControlId 1287
                if ($visibleHandle -ne 0) {
                    $actionDialogHandle = [UInt64] $visibleHandle
                    break
                }
                $nextWindowCheck = (Get-Date).AddMilliseconds(100)
            }
            Start-Sleep -Milliseconds 25
        } while ((Get-Date) -lt $deadline)
        if ($actionDialogHandle -eq 0) {
            # The window snapshot that requested this helper can be one poll
            # old. If the latest native action has a matching end, it already
            # completed and there is no dialog left to click.
            $settledTrace = [string] (Get-RuntimeTraceText)
            $lastBegin = $settledTrace.LastIndexOf(
                'battle-unit-action begin unit=', [StringComparison]::Ordinal)
            $lastEnd = $settledTrace.LastIndexOf(
                'battle-unit-action end unit=', [StringComparison]::Ordinal)
            if ($lastBegin -ge 0 -and $lastEnd -gt $lastBegin) {
                return $true
            }
            throw ('playthrough wait action found neither a 0x117 menu nor ' +
                'a completed native action')
        }
        # Resource 0x117 exposes Wait as button 1291 inside the owner-drawn
        # action dialog. Sending WM_COMMAND 0x050B directly was not equivalent:
        # the native dialog translated it to IDCANCEL, restoring the unit to its
        # starting cell and reopening the action flow. Use the same native
        # control click path already proven by the movement-cancel checkpoint.
        $waitControlPosition = ((10 -band 0xffff) -shl 16) -bor
            (40 -band 0xffff)
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1291 `
            -WindowMatchControlId 1287 `
            -LParam $waitControlPosition `
            -LeftClick `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
            throw ('playthrough wait action failed: ' + ($lines -join '; '))
        }
        $deadline = (Get-Date).AddSeconds(30)
        $menuClosedSince = $null
        do {
            Start-Sleep -Milliseconds 100
            $trace = Get-RuntimeTraceText
            $afterEnd = Get-CumulativeTraceMatchCount `
                -TraceText $trace `
                -Pattern 'battle-unit-action end unit=' `
                -Key 'battle-unit-action-end'
            if ($afterEnd -gt $beforeEnd) {
                return $true
            }
            # The exact dialog that received WM_COMMAND is also authoritative.
            # Waiting for its destruction avoids depending on a trace counter
            # whose cache can be advanced by another lifecycle poll while the
            # native menu is closing.
            $visibleHandle = Get-VisibleNativeDialogHandleForControl `
                -Windows (Get-GameWindows) -ControlId 1287
            $openDialog = Get-OpenReadableDialogDescriptor
            $menuStillOpen = $visibleHandle -ne 0 -or
                ($null -ne $openDialog -and
                    $openDialog.Template -eq 0x0117)
            if ($menuStillOpen) {
                $menuClosedSince = $null
            } elseif ($null -eq $menuClosedSince) {
                $menuClosedSince = Get-Date
            } elseif (((Get-Date) - $menuClosedSince).TotalMilliseconds -ge 200) {
                return $true
            }
        } while ((Get-Date) -lt $deadline)
        return $false
    }

    function Invoke-PlaythroughCancelAction {
        $actionDialogHandle = Get-PlaythroughActionDialogHandle `
            -TimeoutMilliseconds 3000
        if ($actionDialogHandle -eq 0) {
            if (-not $script:playthroughActionMenuPending) {
                return $true
            }
            throw 'playthrough cancel action has no visible 0x117 dialog'
        }
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -WindowHandle $actionDialogHandle `
            -ControlId 0 `
            -Message 0x0111 `
            -WParam 0x0002 `
            -LParam 0 `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { $_ -eq 'sent' })) {
            throw ('playthrough action cancel failed: ' +
                ($lines -join '; '))
        }
        $deadline = (Get-Date).AddSeconds(10)
        do {
            Start-Sleep -Milliseconds 100
            if ((Get-GameWindows) -notmatch
                    'id=1287 class=Button .* visible=True') {
                return $true
            }
        } while ((Get-Date) -lt $deadline)
        return $false
    }

    function Get-PlaythroughActionDialogHandle {
        param(
            [ValidateRange(50, 10000)] [int] $TimeoutMilliseconds = 3000
        )
        $deadline = (Get-Date).AddMilliseconds($TimeoutMilliseconds)
        do {
            $openDialog = Get-OpenReadableDialogDescriptor
            if ($null -ne $openDialog -and
                    $openDialog.Template -eq 0x0117 -and
                    $openDialog.Window -ne 0) {
                return [UInt64] $openDialog.Window
            }
            $visibleHandle = Get-VisibleNativeDialogHandleForControl `
                -Windows (Get-GameWindows) -ControlId 1287
            if ($visibleHandle -ne 0) { return [UInt64] $visibleHandle }
            Start-Sleep -Milliseconds 25
        } while ((Get-Date) -lt $deadline)
        return [UInt64] 0
    }

    function Invoke-PlaythroughEndFriendlyRound {
        $traceBefore = [string] (Get-RuntimeTraceText)
        $sideBefore = Get-CumulativeTraceMatchCount `
            -TraceText $traceBefore -Pattern 'battle-side-round phase=0'
        $transitionBefore = Get-CumulativeTraceMatchCount `
            -TraceText $traceBefore -Pattern 'battle-round-transition begin'
        $transform = Get-LatestMapCursorTransform
        if ($null -eq $transform) {
            throw 'end-of-round map transform is unavailable'
        }
        $occupied = @{}
        foreach ($cell in @(Get-PlaythroughActiveUnitCells)) {
            $occupied[('{0},{1}' -f $cell.X, $cell.Y)] = $true
        }
        $rendered = Get-LatestRenderedUnitPositions
        foreach ($entry in $rendered.Values) {
            $cellX = [int] (($entry.X - $transform.ViewportLeft +
                $transform.OriginX) / 0x30)
            $cellY = [int] (($entry.Y - $transform.ViewportTop +
                $transform.OriginY) / 0x30)
            $occupied[('{0},{1}' -f $cellX, $cellY)] = $true
        }

        $cellSize = 0x30
        # The cursor transform exposes the map cell rendered at the viewport
        # origin. Treating viewport count as a map-coordinate range produced
        # negative client coordinates once the camera had scrolled (for
        # example origin 672,432 and candidate row 7 mapped above the window).
        # Enumerate the logical cells that are actually visible, with a safe
        # edge band so the native selector cannot scroll during the click.
        $edgeMargin = 0x60
        $minimumColumn = [int] [Math]::Ceiling(
            ($transform.OriginX + $edgeMargin) / $cellSize)
        $maximumColumn = [int] [Math]::Floor(
            ($transform.OriginX + $transform.ViewportWidth -
                $edgeMargin) / $cellSize)
        $minimumRow = [int] [Math]::Ceiling(
            ($transform.OriginY + $edgeMargin) / $cellSize)
        $maximumRow = [int] [Math]::Floor(
            ($transform.OriginY + $transform.ViewportHeight -
                $edgeMargin) / $cellSize)
        $centerX = [int] [Math]::Floor(
            ($minimumColumn + $maximumColumn) / 2)
        $centerY = [int] [Math]::Floor(
            ($minimumRow + $maximumRow) / 2)
        $candidates = [System.Collections.Generic.List[object]]::new()
        for ($column = $minimumColumn; $column -le $maximumColumn;
                ++$column) {
            for ($row = $minimumRow; $row -le $maximumRow; ++$row) {
                [void] $candidates.Add([pscustomobject] @{
                    Column = $column
                    Row = $row
                    Distance = [Math]::Abs($column - $centerX) +
                        [Math]::Abs($row - $centerY)
                })
            }
        }
        $candidates = @($candidates | Sort-Object Distance, Row, Column)

        foreach ($candidate in $candidates) {
            $point = Convert-MapCellToClientPoint `
                -X $candidate.Column -Y $candidate.Row `
                -Transform $transform -Center
            $logicalX = [int] $candidate.Column
            $logicalY = [int] $candidate.Row
            $key = '{0},{1}' -f $logicalX, $logicalY
            if ($occupied.ContainsKey($key)) { continue }

            $position = (($point.Y -band 0xffff) -shl 16) -bor
                ($point.X -band 0xffff)
            $moveLines = @(& $controlInvoker `
                -ProcessId $gameProcessId -DesktopName $desktopName `
                -ControlId 0 -WindowMatchControlId 113 `
                -Message 0x0200 -LParam $position `
                -MoveCursor -Post -Activate)
            if (-not ($moveLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('end-of-round cursor move failed: ' +
                    ($moveLines -join '; '))
            }
            Start-Sleep -Milliseconds 60
            foreach ($message in @(0x0204, 0x0205)) {
                $lines = @(& $controlInvoker `
                    -ProcessId $gameProcessId -DesktopName $desktopName `
                    -ControlId 0 -WindowMatchControlId 113 `
                    -Message $message -WParam 2 -LParam $position `
                    -MoveCursor -Post -Activate)
                if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
                    throw ('end-of-round right click failed: ' +
                        ($lines -join '; '))
                }
                Start-Sleep -Milliseconds 40
            }

            # Right-clicking an empty map tile enters the recovered round-end
            # path and opens the native fixed confirmation resource 0x0154.
            # The modal owns input until its PE-defined button 6 is invoked;
            # waiting on synthetic game-window clicks would leave the native
            # round transition blocked. Detect and drive that exact modal,
            # then wait for the recovered side-round phase-zero entry.
            $deadline = (Get-Date).AddSeconds(6)
            $confirmationSent = $false
            do {
                Start-Sleep -Milliseconds 100
                $trace = [string] (Get-RuntimeTraceText)
                $sideAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'battle-side-round phase=0'
                if ($sideAfter -gt $sideBefore) { return $true }
                $transitionAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-round-transition begin'
                if (-not $confirmationSent -and
                        $transitionAfter -gt $transitionBefore) {
                    $confirmation = Get-OpenReadableDialogDescriptor
                    if ($null -ne $confirmation -and
                            [int] $confirmation.Template -eq 0x0154) {
                        [void] (Invoke-OpenFixedConfirmation `
                            -Descriptor $confirmation)
                        $confirmationSent = $true
                        $deadline = (Get-Date).AddSeconds(6)
                    }
                }
            } while ((Get-Date) -lt $deadline)
        }
        return $false
    }

    function Invoke-PlaythroughRightClickCancel {
        $traceBefore = [string] (Get-RuntimeTraceText)
        $cancelTransform = Get-LatestMapCursorTransform
        if ($null -eq $cancelTransform) {
            throw 'right-click cancel has no native map transform'
        }
        # A synthetic button transition without a map coordinate is delivered
        # as (0,0). That point is outside the native map viewport, so target
        # selection never observes the cancellation and the parent window can
        # later open unit information for an unrelated occupied cell. Anchor
        # every right-button transition to the centre of the current viewport,
        # exactly as a real cursor move would.
        $cancelX = $cancelTransform.ViewportLeft +
            [int] ($cancelTransform.ViewportWidth / 2)
        $cancelY = $cancelTransform.ViewportTop +
            [int] ($cancelTransform.ViewportHeight / 2)
        $cancelPosition = (($cancelY -band 0xffff) -shl 16) -bor
            ($cancelX -band 0xffff)
        $cancelPattern =
            'unit-action-selection click unit=\d+ coordinate=255,\d+'
        $cancelledBefore = Get-CumulativeTraceMatchCount `
            -TraceText $traceBefore -Pattern $cancelPattern `
            -Key 'unit-selection-cancel'
        $endBefore = Get-CumulativeTraceMatchCount `
            -TraceText $traceBefore `
            -Pattern 'battle-unit-action end unit=' `
            -Key 'battle-unit-action-end'
        for ($cancelAttempt = 1; $cancelAttempt -le 2; ++$cancelAttempt) {
            # Right-button down and up are distinct native states. Dispatch
            # the first down transition synchronously and hold it long enough
            # for the map selector to observe state 2 before sending up. A
            # posted pair can otherwise be drained together and leave only
            # the final up state, so the selector never sees a cancellation.
            $sendPosted = $cancelAttempt -eq 2
            $moveArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 0
                WindowMatchControlId = 113
                Message = 0x0200
                LParam = $cancelPosition
                MoveCursor = $true
                Activate = $true
            }
            if ($sendPosted) { $moveArguments.Post = $true }
            $moveLines = @(& $controlInvoker @moveArguments)
            if (-not ($moveLines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough right-click cursor move failed: ' +
                    ($moveLines -join '; '))
            }
            Start-Sleep -Milliseconds 60
            $downArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 0
                WindowMatchControlId = 113
                Message = 0x0204
                WParam = 2
                LParam = $cancelPosition
                MoveCursor = $true
                Activate = $true
            }
            if ($sendPosted) { $downArguments.Post = $true }
            $downLines = @(& $controlInvoker @downArguments)
            if (-not ($downLines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough right-click down failed: ' +
                    ($downLines -join '; '))
            }
            Start-Sleep -Milliseconds 300
            $upArguments = @{
                ProcessId = $gameProcessId
                DesktopName = $desktopName
                ControlId = 0
                WindowMatchControlId = 113
                Message = 0x0205
                WParam = 2
                LParam = $cancelPosition
                MoveCursor = $true
                Activate = $true
            }
            if ($sendPosted) { $upArguments.Post = $true }
            $upLines = @(& $controlInvoker @upArguments)
            if (-not ($upLines | Where-Object { $_ -eq 'sent' })) {
                throw ('playthrough right-click up failed: ' +
                    ($upLines -join '; '))
            }
            $deadline = (Get-Date).AddSeconds(4)
            do {
                Start-Sleep -Milliseconds 100
                $trace = [string] (Get-RuntimeTraceText)
                $cancelledAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern $cancelPattern `
                    -Key 'unit-selection-cancel'
                $endAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-unit-action end unit=' `
                    -Key 'battle-unit-action-end'
                if ($cancelledAfter -gt $cancelledBefore -or
                        $endAfter -gt $endBefore) {
                    return $true
                }
                # A right-click can land on an occupied map cell when native
                # target selection has already returned to the action menu.
                # That opens the unit information modal; leave it dismissed
                # and let the caller retry through the still-open 0x117 menu
                # instead of waiting for a cancellation that cannot occur.
                $cancelWindows = Get-GameWindows
                if (Close-UnexpectedUnitInformationDialog `
                        -Windows $cancelWindows) {
                    return $false
                }
            } while ((Get-Date) -lt $deadline)
        }
        return $false
    }

    function Get-PlaythroughAttackResult {
        param(
            [AllowEmptyCollection()] [object[]] $Output
        )
        $results = @($Output | Where-Object {
            $null -ne $_ -and
                $null -ne $_.PSObject.Properties['Attacker'] -and
                $null -ne $_.PSObject.Properties['Target'] -and
                $null -ne $_.PSObject.Properties['Before'] -and
                $null -ne $_.PSObject.Properties['After']
        })
        if ($results.Count -eq 0) { return $null }
        return $results[$results.Count - 1]
    }

    function Invoke-PlaythroughAttackAction {
        param(
            [Parameter(Mandatory = $true)] [int] $Unit,
            [Parameter(Mandatory = $true)] [int] $UnitX,
            [Parameter(Mandatory = $true)] [int] $UnitY,
            [int[]] $PriorityUnits = @(),
            [int[]] $TerminalObjectiveUnits = @(),
            [switch] $AllowNativeMiss
        )
        $actionTraceBefore = [string] (Get-RuntimeTraceText)
        $readyBefore = Get-CumulativeTraceMatchCount `
            -TraceText $actionTraceBefore `
            -Pattern 'unit-action-selection ready unit='
        $unitActionEndPattern =
            '(?m)^battle-unit-action end unit={0} result=' -f [int] $Unit
        $unitActionEndBefore = Get-CumulativeTraceMatchCount `
            -TraceText $actionTraceBefore -Pattern $unitActionEndPattern `
            -Key ('unit-action-end-{0}' -f [int] $Unit)
        $actionDialogHandle = Get-PlaythroughActionDialogHandle `
            -TimeoutMilliseconds 3000
        if ($actionDialogHandle -eq 0) {
            throw 'playthrough attack action found no visible 0x117 menu'
        }
        # Resource 0x117 defines Attack as command 0x0507. The rows are
        # owner-drawn and use dialog units, so a client-pixel coordinate can
        # silently hit a different row after the menu is repositioned or the
        # window DPI changes. Exercise the same WM_COMMAND route as a real
        # button notification; owner-draw hit testing has its own fast
        # differential gate.
        $lines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -WindowHandle $actionDialogHandle `
            -ControlId 0 `
            -Message 0x0111 `
            -WParam 0x0507 `
            -LParam 0 `
            -Post `
            -Activate)
        if (-not ($lines | Where-Object { "$_" -eq 'sent' })) {
            throw ('playthrough attack action failed: ' + ($lines -join '; '))
        }
        # Only the readiness record appended after this Attack command belongs
        # to the current action. Reusing an older record for the same unit can
        # authorize a target click after the actor has moved and its native
        # expansion has become unavailable (0xFF).
        $readyPattern = [regex]::Escape(
            "unit-action-selection ready unit=$([int] $Unit) ") +
            'range=(?<range>\d+) interaction=\d+ class=\d+ ' +
            'expand=(?<expand>\d+)'
        $readyDeadline = (Get-Date).AddSeconds(20)
        $ready = $false
        $readyExpand = 255
        $readyRange = 0
        do {
            Start-Sleep -Milliseconds 100
            $trace = Get-RuntimeTraceText
            $appendedTrace = if ($trace.Length -ge
                    $actionTraceBefore.Length) {
                $trace.Substring($actionTraceBefore.Length)
            } else {
                $trace
            }
            $readyMatches = [regex]::Matches(
                $appendedTrace, $readyPattern)
            if ($readyMatches.Count -gt 0) {
                $readyMatch = $readyMatches[$readyMatches.Count - 1]
                $readyRange = [int] $readyMatch.Groups['range'].Value
                $readyExpand = [int] $readyMatch.Groups['expand'].Value
                $ready = $true
                break
            }
        } while ((Get-Date) -lt $readyDeadline)
        if (-not $ready) {
            throw 'playthrough attack did not enter native target selection'
        }
        if ($readyExpand -eq 255) {
            Write-Output (('playthrough attack unavailable: unit={0} ' +
                'expand=255; returning to the native action menu') -f
                [int] $Unit)
            [void] (Invoke-PlaythroughRightClickCancel)
            # A failed expansion returns from target selection to a fresh
            # 0x117 menu. Waiting there consumes the unit action while keeping
            # the movement that opened this menu. Cancelling the second menu
            # restores the actor to its original cell and repeats the same
            # movement forever.
            if (-not (Invoke-PlaythroughWaitAction)) {
                throw (('playthrough unavailable attack for unit={0} ' +
                    'did not finish its native action menu') -f
                    [int] $Unit)
            }
            $script:playthroughActionMenuPending = $false
            return $null
        }

        $acceptedBefore = Get-CumulativeTraceMatchCount `
            -TraceText $trace `
            -Pattern 'unit-action-selection accepted unit='
        # The ready record precedes map-selection-enter. Entering target mode
        # recenters the native camera, so wait for that entry before binding
        # live target cells through the latest map transform. Reading the
        # pre-entry transform clicks the actor's old screen cell instead of
        # the adjacent enemy and makes a legal attack look unavailable.
        $targetEnterDeadline = (Get-Date).AddSeconds(3)
        do {
            Start-Sleep -Milliseconds 50
            $targetEntryTrace = Get-RuntimeTraceText
            $targetEntryTail = if ($targetEntryTrace.Length -ge
                    $actionTraceBefore.Length) {
                $targetEntryTrace.Substring($actionTraceBefore.Length)
            } else { $targetEntryTrace }
            if ($targetEntryTail -match 'map-selection-enter mode=1 ') {
                break
            }
        } while ((Get-Date) -lt $targetEnterDeadline)
        Start-Sleep -Milliseconds 80
        $attackHoverBeginsBefore = Get-CumulativeTraceMatchCount `
            -TraceText $trace -Pattern 'hover-wait phase=begin' `
            -Key 'hover-begin'
        $attackDialoguesAcknowledged = 0
        $positions = Get-LatestRenderedUnitPositions
        # A unit can move before opening the action menu. In that case the
        # newest rendered frame still contains the actor's pre-move sprite
        # while the action selector has already recomputed the native camera.
        # Subtracting the sprite delta would then translate every target by
        # the actor's movement distance rather than the camera displacement,
        # causing valid adjacent enemies to be clicked three cells away.
        # Re-project the authoritative live unit cells through the latest
        # native map transform whenever both are available.
        $targetTransform = Get-LatestMapCursorTransform
        $targetLiveUnits = @(Get-LiveBattleUnitRoster)
        $positionsUseLiveTransform = $null -ne $targetTransform -and
            $targetLiveUnits.Count -gt 0
        if ($positionsUseLiveTransform) {
            $positions = @{}
            $targetLiveUnitsBySlot = @{}
            foreach ($targetLiveUnit in $targetLiveUnits) {
                $targetLiveUnitsBySlot[[int] $targetLiveUnit.Unit] =
                    $targetLiveUnit
                $positions[[int] $targetLiveUnit.Unit] =
                    Convert-MapCellToClientPoint `
                        -X ([int] $targetLiveUnit.X) `
                        -Y ([int] $targetLiveUnit.Y) `
                        -Transform $targetTransform
            }
        } else {
            $targetLiveUnitsBySlot = @{}
        }
        $statuses = Get-LatestUnitStatuses
        # Entering the action selector centres or scrolls the map. Render
        # coordinates recorded before that camera change are stale screen
        # positions; translate them by the attacker's observed screen delta
        # instead of clicking where the target used to be.
        $renderedUnitPosition = $positions[$Unit]
        $cameraDeltaX = if (-not $positionsUseLiveTransform -and
                $null -ne $renderedUnitPosition) {
            [int] $renderedUnitPosition.X - [int] $UnitX
        } else {
            0
        }
        $cameraDeltaY = if (-not $positionsUseLiveTransform -and
                $null -ne $renderedUnitPosition) {
            [int] $renderedUnitPosition.Y - [int] $UnitY
        } else {
            0
        }
        $targets = @($enemyUnits | Where-Object {
            -not $script:playthroughDefeatedEnemies.Contains([int] $_) -and
                $positions.ContainsKey($_) -and
                (-not $statuses.ContainsKey($_) -or
                    $statuses[$_].Hp -gt 0)
        } | ForEach-Object {
            $rawTargetPosition = $positions[$_]
            $targetPosition = [pscustomobject] @{
                X = [int] $rawTargetPosition.X - $cameraDeltaX
                Y = [int] $rawTargetPosition.Y - $cameraDeltaY
            }
            $liveTarget = $targetLiveUnitsBySlot[[int] $_]
            $liveAttacker = $targetLiveUnitsBySlot[[int] $Unit]
            $liveCellDistance = if ($null -ne $liveTarget -and
                    $null -ne $liveAttacker) {
                [Math]::Abs([int] $liveTarget.X - [int] $liveAttacker.X) +
                    [Math]::Abs([int] $liveTarget.Y - [int] $liveAttacker.Y)
            } else {
                [int]::MaxValue
            }
            [pscustomobject] @{
                Unit = $_
                X = $targetPosition.X
                Y = $targetPosition.Y
                LiveCellDistance = $liveCellDistance
                Hp = if ($statuses.ContainsKey($_)) {
                    [int] $statuses[$_].Hp
                } else {
                    [int]::MaxValue
                }
                Distance =
                    [Math]::Abs($targetPosition.X - $UnitX) +
                    [Math]::Abs($targetPosition.Y - $UnitY)
            }
        } | Where-Object {
            # The ready record is the native Attack command's authoritative
            # range. The rendered roster can contain dozens of enemies inside
            # the viewport's broad seven-cell preference band, but target
            # selection only accepts units inside this exact native range.
            # Attempting out-of-range units first spent minutes walking the
            # cursor over invalid cells and delayed a valid adjacent attack.
            $_.LiveCellDistance -le [Math]::Max(1, [int] $readyRange)
        } | Sort-Object @{
            Expression = {
                if ($PriorityUnits -contains [int] $_.Unit) { 0 } else { 1 }
            }
        }, LiveCellDistance, Hp, Distance)
        $selectedTarget = $null
        $targetSelectionStalled = $false
        foreach ($target in $targets) {
            # A rejected neighbour rebuilds the native marker loop and may
            # also recenter the map. Rebind the candidate to the latest live
            # cell and camera before every click instead of reusing the
            # screen point computed when target selection first opened.
            $currentTargetTransform = Get-LatestMapCursorTransform
            $currentTargetRoster = @(Get-LiveBattleUnitRoster)
            $currentTargetUnit = @($currentTargetRoster | Where-Object {
                [int] $_.Unit -eq [int] $target.Unit
            }) | Select-Object -First 1
            if ($null -ne $currentTargetTransform -and
                    $null -ne $currentTargetUnit) {
                $currentTargetPoint = Convert-MapCellToClientPoint `
                    -X ([int] $currentTargetUnit.X) `
                    -Y ([int] $currentTargetUnit.Y) `
                    -Transform $currentTargetTransform
                $target.X = [int] $currentTargetPoint.X
                $target.Y = [int] $currentTargetPoint.Y
            }
            $traceBeforeClick = [string] (Get-RuntimeTraceText)
            $clicksBefore = Get-CumulativeTraceMatchCount `
                -TraceText $traceBeforeClick `
                -Pattern 'unit-action-selection click unit='
            $rejectsBefore = Get-CumulativeTraceMatchCount `
                -TraceText $traceBeforeClick `
                -Pattern 'unit-action-selection reject='
            $selectionEntersBefore = Get-CumulativeTraceMatchCount `
                -TraceText $traceBeforeClick `
                -Pattern 'map-selection-enter mode=1 ' `
                -Key 'playthrough-map-selection-mode-one'
            Invoke-StoryMouseClick `
                -X $target.X -Y $target.Y `
                -Synchronous -SyntheticCursor -ExactCursor
            $acceptDeadline = (Get-Date).AddSeconds(2)
            do {
                Start-Sleep -Milliseconds 40
                $trace = Get-RuntimeTraceText
                $acceptedAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'unit-action-selection accepted unit='
                if ($acceptedAfter -gt $acceptedBefore) {
                    # Hit-testing can accept a different occupied unit than the
                    # candidate whose screen coordinate was clicked (for
                    # example when two sprite feet share one tile hit box).
                    # The native accepted record is authoritative.  Keeping the
                    # pre-click candidate here makes the settlement matcher wait
                    # for damage that belongs to a unit the native game never
                    # selected.
                    $acceptedMatches = [regex]::Matches(
                        $trace,
                        'unit-action-selection accepted unit=\d+ ' +
                        'target=(?<target>\d+)')
                    $acceptedUnit = [int] $acceptedMatches[
                        $acceptedMatches.Count - 1].Groups['target'].Value
                    $selectedTarget = @($targets | Where-Object {
                        [int] $_.Unit -eq $acceptedUnit
                    }) | Select-Object -First 1
                    if ($null -eq $selectedTarget) {
                        # Preserve the clicked screen point for diagnostics,
                        # while still matching settlement against the native
                        # target identity.
                        $selectedTarget = [pscustomobject] @{
                            Unit = $acceptedUnit
                            X = $target.X
                            Y = $target.Y
                            Distance = $target.Distance
                        }
                    }
                    break
                }
                $clicksAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'unit-action-selection click unit='
                $rejectsAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'unit-action-selection reject='
                if ($clicksAfter -gt $clicksBefore -and
                        $rejectsAfter -gt $rejectsBefore) {
                    # select_unit_action calls the native message routine for
                    # an unavailable marker cell and only then re-enters its
                    # map-selection loop. Sending another target while that
                    # routine owns input consumes the new move/click as the
                    # message acknowledgement. Wait for the exact re-entry
                    # boundary before advancing to the next candidate.
                    $selectionRearmed = Wait-PlaythroughMapSelectionRearmed `
                        -EnterCountBefore $selectionEntersBefore `
                        -TimeoutMilliseconds 3000
                    if (-not $selectionRearmed) {
                        # Rejecting a target cell displays the native title
                        # notice before select_map_interaction is entered
                        # again. That notice consumes an acknowledgement click;
                        # cancelling the whole action here discarded a valid
                        # movement and made the next policy pass wait for a new
                        # active round that could not start.
                        $ackTransform = Get-LatestMapCursorTransform
                        if ($null -ne $ackTransform) {
                            $ackX = $ackTransform.ViewportLeft +
                                [int] ($ackTransform.ViewportWidth / 2)
                            $ackY = $ackTransform.ViewportTop +
                                [int] ($ackTransform.ViewportHeight / 2)
                            Invoke-StoryMouseClick `
                                -X $ackX -Y $ackY `
                                -Synchronous -SyntheticCursor -ExactCursor
                            $selectionRearmed =
                                Wait-PlaythroughMapSelectionRearmed `
                                    -EnterCountBefore $selectionEntersBefore `
                                    -TimeoutMilliseconds 3000
                        }
                    }
                    if (-not $selectionRearmed) {
                        Write-Output (('playthrough attack target rejection ' +
                            'did not rearm native selection: unit={0} ' +
                            'target={1} point={2},{3}') -f
                            $Unit, $target.Unit, $target.X, $target.Y)
                        $targetSelectionStalled = $true
                    }
                    break
                }
            } while ((Get-Date) -lt $acceptDeadline)
            if ($null -ne $selectedTarget) { break }
            if ($targetSelectionStalled) { break }
        }
        if ($null -eq $selectedTarget) {
            Write-Output (('playthrough attack target list exhausted: ' +
                'unit={0} rendered-targets={1}') -f $Unit, $targets.Count)
            # A ready event with expansion result 0xFF returns from target
            # selection to the still-open action menu. That menu is itself a
            # readable dialog, but it is not a story modal and must be closed
            # through its native Cancel control before any right-click probe.
            $exhaustedMenuDeadline = (Get-Date).AddSeconds(3)
            do {
                if ((Get-GameWindows) -match
                        'id=1287 class=Button .* visible=True') {
                    if (Invoke-PlaythroughCancelAction) {
                        return $null
                    }
                    throw 'playthrough could not close the exhausted unit action menu'
                }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $exhaustedMenuDeadline)
            # Native target selection can publish a modal explanation after
            # rejecting every visible target. While that dialog owns input,
            # a right-click never reaches the selection loop. Acknowledge the
            # modal at its own window first, then let native Cancel handle the
            # still-open target selector.
            $exhaustedTrace = [string] (Get-RuntimeTraceTailText `
                -MaximumLength 4194304)
            $dialogBegins = Get-CumulativeTraceMatchCount `
                -TraceText $exhaustedTrace `
                -Pattern 'readable-dialog-box begin '
            $dialogEnds = Get-CumulativeTraceMatchCount `
                -TraceText $exhaustedTrace `
                -Pattern 'readable-dialog-box end '
            if ($dialogBegins -gt $dialogEnds) {
                $dialoguePoint = Get-LatestStoryClickPoint
                if ($null -eq $dialoguePoint) {
                    $dialoguePoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $dialoguePoint.X -Y $dialoguePoint.Y
                Start-Sleep -Milliseconds 150
            }
            $cancelWindows = Get-GameWindows
            if (Close-UnexpectedUnitInformationDialog `
                    -Windows $cancelWindows) {
                Start-Sleep -Milliseconds 250
                $cancelWindows = Get-GameWindows
            }
            $cancelRoundHandle =
                Get-VisibleNativeDialogHandleForControl `
                    -Windows $cancelWindows -ControlId 1332
            if ($cancelRoundHandle -ne 0) {
                $cancelRoundLines = @(& $controlInvoker `
                    -ProcessId $gameProcessId `
                    -DesktopName $desktopName `
                    -ControlId 6 `
                    -WindowHandle $cancelRoundHandle `
                    -Message 0x00F5 `
                    -Activate)
                if (-not ($cancelRoundLines |
                        Where-Object { $_ -eq 'sent' })) {
                    throw ('round confirmation during target cancellation failed: ' +
                        ($cancelRoundLines -join '; '))
                }
                Start-Sleep -Milliseconds 250
            }
            if (-not (Invoke-PlaythroughRightClickCancel)) {
                $failureWindows = Get-GameWindows
                if (Close-UnexpectedUnitInformationDialog `
                        -Windows $failureWindows) {
                    Start-Sleep -Milliseconds 100
                    $failureWindows = Get-GameWindows
                }
                # A rejected cell returns to the existing action dialog. Its
                # native Cancel command is the authoritative way out; posting
                # a right-click to the disabled map parent can instead open
                # the occupied cell's unit-information modal.
                $openMenu = Get-OpenReadableDialogDescriptor
                $visibleMenu = Get-VisibleNativeDialogHandleForControl `
                    -Windows $failureWindows -ControlId 1287
                if ($visibleMenu -ne 0 -or
                        ($null -ne $openMenu -and
                            [int] $openMenu.Template -eq 0x0117)) {
                    if (Invoke-PlaythroughCancelAction) {
                        return $null
                    }
                }
                $failureTail = Get-RuntimeTraceTailText `
                    -MaximumLength 32768
                throw (('playthrough attack could not cancel target ' +
                    'selection; windows={0}; trace-tail={1}') -f
                    (($failureWindows -split '\r?\n') -join ' | '),
                    (($failureTail -split '\r?\n' | Select-Object -Last 12) -join ' | '))
            }
            return $null
        }

        # Target selection can be followed by a counterattack. Match this
        # action's outgoing attacker/defender pair from the outset, and fail as
        # soon as the unit completes without publishing that settlement.
        $structuredDamagePattern = '^action-panel-attack-damage attacker={0} ' +
            'defender={1} before=(?<before>\d+) ' +
            'requested=\d+ after=(?<after>\d+)\s*$'
        $structuredDamagePattern = [string]::Format(
            $structuredDamagePattern, [int] $Unit,
            [int] $selectedTarget.Unit)
        $damageMatchPattern =
            '(?m)^action-panel-attack-damage attacker={0} defender={1} ' -f
                [int] $Unit, [int] $selectedTarget.Unit
        # The pre-attack snapshot is authoritative for this one settlement.
        # Do not consult the incremental count cache here: an entry advanced
        # by an earlier poll can sit past a newly appended line while its
        # cached count still reflects the old trace, which made a completed
        # lethal attack look as though no damage record had been published.
        $damageBefore = ([regex]::Matches(
            $actionTraceBefore, $damageMatchPattern)).Count
        # combat_score performs its native probability check before damage.
        # A zero attack score is therefore an original-game miss, not a
        # missing settlement. Full-scenario driving accepts that branch only
        # when the exact target publishes the zero-score action panel and the
        # unit action completes; the focused attack gate remains damage-only.
        $nativeMissPanelPattern =
            '(?m)^action-panel-value index=0 unit={0} attack=0 ' -f
                [int] $selectedTarget.Unit
        $nativeMissPanelBefore = Get-CumulativeTraceMatchCount `
            -TraceText $actionTraceBefore -Pattern $nativeMissPanelPattern `
            -Key ('native-miss-panel-{0}-{1}' -f [int] $Unit,
                [int] $selectedTarget.Unit)
        $attackStartedAt = [Diagnostics.Stopwatch]::StartNew()
        $focusedAttackStallSeconds = [Math]::Max(
            5, [Math]::Min($PlaythroughStallTimeoutSeconds, 30))

        # The native attack includes the scripted post-hit dialogue, unit
        # animation and action-restore loop. Target selection itself starts the
        # action; it must not be followed by a second attack click. At 5x the
        # complete path can still emit a large amount of trace. Use sustained
        # absence of new trace as the failure signal instead of a fixed
        # multi-minute deadline: legitimate progress extends the deadline,
        # while a deadlocked native call fails within the configured stall.
        $damageDeadline = (Get-Date).AddSeconds($focusedAttackStallSeconds)
        $lastDamageTraceLength = -1
        $nextDamageHeartbeat = (Get-Date).AddSeconds(5)
        $nextSettlementDialogCheck = Get-Date
        do {
            Start-Sleep -Milliseconds 100
            if ((Get-Date) -ge $nextSettlementDialogCheck) {
                $settlementWindows = Get-GameWindows
                if (Close-UnexpectedUnitInformationDialog `
                        -Windows $settlementWindows) {
                    Write-Output ('playthrough attack closed an unexpected ' +
                        'native unit-information dialog')
                    $nextSettlementDialogCheck = (Get-Date).AddMilliseconds(750)
                    continue
                }
                $nextSettlementDialogCheck = (Get-Date).AddMilliseconds(750)
            }
            $currentTrace = [string] (Get-RuntimeTraceText)
            if ($currentTrace.Length -gt $lastDamageTraceLength) {
                $lastDamageTraceLength = $currentTrace.Length
                $damageDeadline = (Get-Date).AddSeconds(
                    $focusedAttackStallSeconds)
            }
            $appendedDamageTrace = if ($currentTrace.Length -ge
                    $actionTraceBefore.Length) {
                $currentTrace.Substring($actionTraceBefore.Length)
            } else {
                $currentTrace
            }
            $damageAfter = $damageBefore + ([regex]::Matches(
                $appendedDamageTrace, $damageMatchPattern)).Count
            if ($damageAfter -gt $damageBefore) { break }
            $settlementActionEndAfter = Get-CumulativeTraceMatchCount `
                -TraceText $currentTrace -Pattern $unitActionEndPattern `
                -Key ('unit-action-end-{0}' -f [int] $Unit)
            if ($settlementActionEndAfter -gt $unitActionEndBefore) {
                if ($AllowNativeMiss) {
                    $nativeMissPanelAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $currentTrace `
                        -Pattern $nativeMissPanelPattern `
                        -Key ('native-miss-panel-{0}-{1}' -f [int] $Unit,
                            [int] $selectedTarget.Unit)
                    if ($nativeMissPanelAfter -gt $nativeMissPanelBefore) {
                        $nativeMissStatuses = Get-LatestUnitStatuses
                        $nativeMissSnapshot =
                            $nativeMissStatuses[$selectedTarget.Unit]
                        $nativeMissHp = if ($null -ne $nativeMissSnapshot -and
                                $null -ne $nativeMissSnapshot.PSObject.
                                    Properties['Hp']) {
                            [int] $nativeMissSnapshot.Hp
                        } else {
                            -1
                        }
                        return [pscustomobject] @{
                            Attacker = $Unit
                            Target = $selectedTarget.Unit
                            X = $selectedTarget.X
                            Y = $selectedTarget.Y
                            Before = $nativeMissHp
                            After = $nativeMissHp
                            Missed = $true
                            SettlementSeconds = [Math]::Round(
                                $attackStartedAt.Elapsed.TotalSeconds, 3)
                        }
                    }
                }
                throw (('playthrough attack completed without outgoing ' +
                    'damage: attacker={0} defender={1}') -f
                    $Unit, $selectedTarget.Unit)
            }
            # Some native attacks run an action-restore dialogue before the
            # structured damage event. The dialogue blocks in hover-wait and
            # requires the same real move-before-click path as story text.
            $attackHoverBeginsAfter = Get-CumulativeTraceMatchCount `
                -TraceText $currentTrace -Pattern 'hover-wait phase=begin' `
                -Key 'hover-begin'
            if ($attackHoverBeginsAfter -gt
                    ($attackHoverBeginsBefore + $attackDialoguesAcknowledged)) {
                if ($attackDialoguesAcknowledged -ge 8) {
                    throw ('attack dialogue did not close after eight ' +
                        'native acknowledgements')
                }
                $dialoguePoint = Get-LatestStoryClickPoint
                if ($null -eq $dialoguePoint) {
                    $dialoguePoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $dialoguePoint.X -Y $dialoguePoint.Y `
                    -RequireHoverCompletion
                ++$attackDialoguesAcknowledged
                Start-Sleep -Milliseconds 250
                continue
            }
            if ((Get-Date) -ge $nextDamageHeartbeat) {
                $lastTraceLine = Get-Content `
                    -LiteralPath $tracePath -Tail 1 `
                    -ErrorAction SilentlyContinue
                Write-Warning ((('attack settlement poll: path={0} ' +
                    'damageBefore={1} damageNow={2} lastTrace={3}') -f
                    $tracePath, $damageBefore, $damageAfter,
                    $lastTraceLine))
                $nextDamageHeartbeat = (Get-Date).AddSeconds(5)
            }
        } while ((Get-Date) -lt $damageDeadline)
        if ($damageAfter -le $damageBefore) {
            $currentTrace = [string] (Get-RuntimeTraceText)
            $appendedDamageTrace = if ($currentTrace.Length -ge
                    $actionTraceBefore.Length) {
                $currentTrace.Substring($actionTraceBefore.Length)
            } else {
                $currentTrace
            }
            $damageAfter = $damageBefore + ([regex]::Matches(
                $appendedDamageTrace, $damageMatchPattern)).Count
        }
        if ($damageAfter -le $damageBefore) {
            Write-Warning ((('playthrough attack damage timeout: trace={0} ' +
                'matchesBefore={1} matchesAfter={2}') -f
                $tracePath, $damageBefore, $damageAfter))
            throw (('playthrough attack stalled for {0}s without trace ' +
                'progress before HP settlement') -f
                $focusedAttackStallSeconds)
        }
        $damage = @(
            [regex]::Matches(
                $currentTrace,
                '(?m)^action-panel-attack-damage [^\r\n]*') |
                Select-Object -Skip $damageBefore |
                ForEach-Object {
                    $damageMatch = [regex]::Match(
                        $_.Value, $structuredDamagePattern)
                    if ($damageMatch.Success) {
                        [pscustomobject] @{
                            Before = [int] $damageMatch.Groups['before'].Value
                            After = [int] $damageMatch.Groups['after'].Value
                        }
                    }
                })
        if ($damage.Count -eq 0) {
            throw 'playthrough attack did not publish structured damage'
        }
        $lastDamage = $damage[$damage.Count - 1]
        $before = [int] $lastDamage.Before
        $after = [int] $lastDamage.After
        if ($after -ge $before) {
            throw (('playthrough attack did not reduce target HP: ' +
                'attacker={0} defender={1} before={2} after={3}') -f
                $Unit, $selectedTarget.Unit, $before, $after)
        }
        # A loaded victory-edge checkpoint deliberately stops before the last
        # objective falls. Once that exact unit reaches zero HP, the native
        # post-action script can replace the normal battle input loop. Do not
        # wait for a candidate count that will never be republished.
        $expectTerminalHandoff = $after -eq 0 -and
            $TerminalObjectiveUnits -contains [int] $selectedTarget.Unit -and
            @($TerminalObjectiveUnits | Where-Object {
                [int] $_ -ne [int] $selectedTarget.Unit -and
                    -not $script:playthroughDefeatedEnemies.Contains([int] $_)
            }).Count -eq 0
        $menuDeadline = (Get-Date).AddSeconds(
            [Math]::Min($focusedAttackStallSeconds, 10))
        do {
            Start-Sleep -Milliseconds 100
            $windows = Get-GameWindows
            if ($windows -notmatch 'id=1287 class=Button .* visible=True') {
                break
            }
        } while ((Get-Date) -lt $menuDeadline)
        # Hiding the action menu is not the end of the native unit action.
        # The attack, hit settlement, dialogue and action-restore sequence can
        # still be running. Wait until this unit reports completion and the
        # battle input loop has resumed before selecting another unit.
        $actionEndDeadline = (Get-Date).AddSeconds($focusedAttackStallSeconds)
        $lastPostActionProgress = ''
        $actionEnded = $false
        $inputResumed = $false
        $terminalHandoffStarted = $false
        $script:playthroughNativeTerminalHandoff = $null
        $nativeSaveCompleted = $false
        $lastDialogueClickAt = -1
        do {
            Start-Sleep -Milliseconds 100
            $postActionTrace = [string] (Get-RuntimeTraceText)
            $actionEndAfter = Get-CumulativeTraceMatchCount `
                -TraceText $postActionTrace -Pattern $unitActionEndPattern `
                -Key ('unit-action-end-{0}' -f [int] $Unit)
            if ($actionEndAfter -gt $unitActionEndBefore) {
                $actionEnded = $true
            }
            $lastActionEnd = $postActionTrace.LastIndexOf(
                'battle-unit-action end unit={0} result=' -f [int] $Unit,
                [StringComparison]::Ordinal)
            # A scripted line can block before battle-unit-action end. Handle
            # it whether it appears before or after that completion marker;
            # waiting for action end first deadlocks on the hover-wait itself.
            $lastRestoreBegin = $postActionTrace.LastIndexOf(
                'action-restore begin text=',
                [StringComparison]::Ordinal)
            $lastHoverWait = $postActionTrace.LastIndexOf(
                'hover-wait phase=begin',
                [StringComparison]::Ordinal)
            # A special attack can publish dozens of animation frames before
            # its action-end marker. Those frames are authoritative native
            # progress; counting only restore/hover markers made a live
            # animation look stalled and killed the run mid-frame.
            $lastActionFrame = $postActionTrace.LastIndexOf(
                ('battle-action-frame actor={0} ' -f [int] $Unit),
                [StringComparison]::Ordinal)
            # Extend the stall deadline only when the native action script
            # advances. The trace also contains render diagnostics, so total
            # file growth is not evidence that a blocked modal is progressing.
            # A single post-hit script can legitimately contain many restore
            # steps after its old twelve-step acceptance window (observed
            # actions 59/1/34 alternating in the native trace).
            $postActionProgress = '{0}:{1}:{2}:{3}' -f
                $lastActionEnd, $lastRestoreBegin, $lastHoverWait,
                $lastActionFrame
            if ($postActionProgress -ne $lastPostActionProgress) {
                $lastPostActionProgress = $postActionProgress
                $actionEndDeadline = (Get-Date).AddSeconds(
                    $focusedAttackStallSeconds)
            }
            $openDialog = Get-OpenReadableDialogDescriptor
            if ($null -ne $openDialog -and $openDialog.Template -eq 0x0152) {
                # The natural post-battle save selector is resource 0x152.
                # Never acknowledge it as story text: it owns a list control
                # and confirmation button, and generic centre clicks cannot
                # satisfy its native DialogBoxParamA lifetime.
                [void] (Invoke-OpenNativeSaveDialog -SlotIndex 0)
                $nativeSaveCompleted = $true
                $actionEnded = [bool] $actionEnded
                if ($actionEnded) { break }
                continue
            }
            if ($null -ne $openDialog -and $openDialog.Template -eq 0x00C1) {
                $script:playthroughNativeTerminalHandoff = [ordered] @{
                    template = [int] $openDialog.Template
                    source = 'post-action-dialog'
                }
                $terminalHandoffStarted = $true
                break
            }
            if ($lastRestoreBegin -gt $lastActionEnd -and
                    $lastHoverWait -gt $lastRestoreBegin -and
                    $lastHoverWait -ne $lastDialogueClickAt) {
                $dialoguePoint = Get-LatestStoryClickPoint
                if ($null -eq $dialoguePoint) {
                    $dialoguePoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $dialoguePoint.X -Y $dialoguePoint.Y `
                    -RequireHoverCompletion
                if ($null -ne $script:playthroughNativeTerminalHandoff) {
                    $terminalHandoffStarted = $true
                    break
                }
                $lastDialogueClickAt = $lastHoverWait
                Start-Sleep -Milliseconds 250
            }
            $postActionDialogBegins = Get-CumulativeTraceMatchCount `
                -TraceText $postActionTrace `
                -Pattern 'readable-dialog-box begin '
            $postActionDialogEnds = Get-CumulativeTraceMatchCount `
                -TraceText $postActionTrace `
                -Pattern 'readable-dialog-box end '
            $postActionMenuVisible = $windows -match
                'id=1287 class=Button .* visible=True'
            if ($postActionDialogBegins -gt $postActionDialogEnds -and
                    -not $postActionMenuVisible) {
                $dialoguePoint = Get-LatestStoryClickPoint
                if ($null -eq $dialoguePoint) {
                    $dialoguePoint = [pscustomobject] @{
                        X = 0x140
                        Y = 0xDC
                    }
                }
                Invoke-PlaythroughDialogueClick `
                    -X $dialoguePoint.X -Y $dialoguePoint.Y
                if ($null -ne $script:playthroughNativeTerminalHandoff) {
                    $terminalHandoffStarted = $true
                    break
                }
                Start-Sleep -Milliseconds 250
            }
            if ($actionEnded) {
                if ($expectTerminalHandoff -and
                        (Test-NativeBattlePostActionHandoff `
                            -TraceText $postActionTrace `
                            -AfterOffset ([Math]::Max(0, $lastActionEnd)))) {
                    $terminalHandoffStarted = $true
                    break
                }
                $lastCandidateCount = $postActionTrace.LastIndexOf(
                    'battle-active-candidate-count value=',
                    [StringComparison]::Ordinal)
                if ($lastActionEnd -ge 0 -and
                        $lastCandidateCount -gt $lastActionEnd) {
                    $inputResumed = $true
                    break
                }
            }
        } while ((Get-Date) -lt $actionEndDeadline)
        if (-not $actionEnded -and -not $nativeSaveCompleted) {
            throw ('playthrough attack unit action did not complete: unit={0}' -f
                $Unit)
        }
        if (-not $inputResumed -and -not $nativeSaveCompleted -and
                -not $terminalHandoffStarted) {
            throw ('battle input loop did not resume after attack: unit={0}' -f
                $Unit)
        }
        # One native action can publish multiple outgoing damage records
        # (for example a normal hit followed by a special/extra hit). The
        # initial poll intentionally stops at the first record so a miss or
        # stalled settlement fails quickly, but the action result must use the
        # complete chain. Re-read after battle-unit-action end and take the
        # final cumulative HP value; otherwise the driver treats a defeated
        # target as alive and issues unrelated movement commands.
        $settlementTrace = [string] (Get-RuntimeTraceText)
        $settlementDamage = @(
            [regex]::Matches(
                $settlementTrace,
                '(?m)^action-panel-attack-damage [^\r\n]*') |
                Select-Object -Skip $damageBefore |
                ForEach-Object {
                    $settlementMatch = [regex]::Match(
                        $_.Value, $structuredDamagePattern)
                    if ($settlementMatch.Success) {
                        [pscustomobject] @{
                            Before = [int] $settlementMatch.Groups[
                                'before'].Value
                            After = [int] $settlementMatch.Groups[
                                'after'].Value
                        }
                    }
                })
        if ($settlementDamage.Count -eq 0) {
            throw 'playthrough attack lost its structured damage chain'
        }
        $lastSettlementDamage =
            $settlementDamage[$settlementDamage.Count - 1]
        $before = [int] $lastSettlementDamage.Before
        $after = [int] $lastSettlementDamage.After
        if ($after -ge $before) {
            throw (('playthrough attack chain did not reduce target HP: ' +
                'attacker={0} defender={1} before={2} after={3}') -f
                $Unit, $selectedTarget.Unit, $before, $after)
        }
        return [pscustomobject] @{
            Attacker = $Unit
            Target = $selectedTarget.Unit
            X = $selectedTarget.X
            Y = $selectedTarget.Y
            Before = $before
            After = $after
            Missed = $false
            StageTransitioned = $nativeSaveCompleted
            TerminalHandoffStarted = $terminalHandoffStarted
            SettlementSeconds = [Math]::Round(
                $attackStartedAt.Elapsed.TotalSeconds, 3)
        }
    }

    function Get-LatestDialogActionQuery {
        param(
            [Parameter(Mandatory = $true)]
            [string] $TraceText
        )
        if ([string]::IsNullOrEmpty($TraceText)) { return $null }

        # Runtime traces can grow quickly. The current modal query and its
        # geometry are always at the tail, so avoid matching the whole file.
        # Native traces include pointer and rendering diagnostics. Keep enough
        # recent history that a modal query remains discoverable even while
        # the scene continues to render behind it.
        $tailLength = [Math]::Min(4194304, $TraceText.Length)
        $traceTail = $TraceText.Substring($TraceText.Length - $tailLength)
        $matches = [regex]::Matches(
            $traceTail,
            '(?m)^dialog-action-query rows=(?<rows>\d+) ' +
            'panel_x=(?<panelX>-?\d+) row0=(?<row0>\d+) ' +
            'row1=(?<row1>\d+) row2=(?<row2>\d+)\r?$')
        if ($matches.Count -eq 0) { return $null }

        $match = $matches[$matches.Count - 1]
        return [pscustomobject] @{
            Rows = [int] $match.Groups['rows'].Value
            PanelX = [int] $match.Groups['panelX'].Value
            Row0 = [int] $match.Groups['row0'].Value
            Row1 = [int] $match.Groups['row1'].Value
            Row2 = [int] $match.Groups['row2'].Value
        }
    }

    function Test-CampaignTransitionPending {
        param(
            [Parameter(Mandatory = $true)]
            [string] $TraceText
        )
        if ([string]::IsNullOrEmpty($TraceText)) { return $false }
        $commandAt = $TraceText.LastIndexOf(
            'sequence-command code=10 ', [StringComparison]::Ordinal)
        $resultAt = $TraceText.LastIndexOf(
            'sequence-result code=10 result=', [StringComparison]::Ordinal)
        return $commandAt -gt $resultAt
    }

    function Invoke-DialogFirstChoice {
        param(
            [Parameter(Mandatory = $true)]
            $Query,
            [int] $NestedDepth = 0,
            [int] $ChoiceIndex = -1
        )
        if ($null -eq $Query -or $Query.Rows -lt 1 -or $Query.PanelX -lt 0) {
            throw 'dialog action query has no clickable first row'
        }
        if ($NestedDepth -gt 8) {
            throw 'dialog action queries nested more than eight levels'
        }

        $beforeSequenceCommands = Get-CumulativeTraceMatchCount `
            -TraceText $storyTrace -Pattern 'sequence-command code='
        $beforeCampaignStages = Get-CumulativeTraceMatchCount `
            -TraceText $storyTrace -Pattern '(?m)^campaign-transition stage='
        $beforeHoverBegins = Get-CumulativeTraceMatchCount `
            -TraceText $storyTrace -Pattern 'hover-wait phase=begin'
        $beforeDialogSelections = Get-CumulativeTraceMatchCount `
            -TraceText $storyTrace -Pattern 'dialog-action-query selected='
        $beforeDialogQueries = Get-CumulativeTraceMatchCount `
            -TraceText $storyTrace -Pattern 'dialog-action-query rows='
        $choiceIndex = if ($ChoiceIndex -ge 0) {
            $ChoiceIndex
        } else {
            0
        }
        if ($ChoiceIndex -lt 0 -and $env:CAOCAO_GATE_STORY_CHOICE_INDEX) {
            $choiceIndex = [int] $env:CAOCAO_GATE_STORY_CHOICE_INDEX
        }
        if ($choiceIndex -lt 0 -or $choiceIndex -ge $Query.Rows) {
            throw ('story choice index {0} is outside the {1} available rows' -f
                $choiceIndex, $Query.Rows)
        }
        $choiceRow = if ($choiceIndex -eq 0) {
            $Query.Row0
        } elseif ($choiceIndex -eq 1) {
            $Query.Row1
        } else {
            $Query.Row2
        }
        $choiceX = $Query.PanelX + 24
        $choiceY = $choiceRow + 4
        Invoke-StoryMouseClick -X $choiceX -Y $choiceY

        $choiceDeadline = (Get-Date).AddSeconds(15)
        $choiceAdvanced = $false
        do {
            if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                throw 'game exited while selecting a story choice'
            }
            Start-Sleep -Milliseconds 100
            $script:storyTrace = [string] (Get-RuntimeTraceText)
            $afterSequenceCommands = Get-CumulativeTraceMatchCount `
                -TraceText $script:storyTrace -Pattern 'sequence-command code='
            $afterCampaignStages = Get-CumulativeTraceMatchCount `
                -TraceText $script:storyTrace `
                -Pattern '(?m)^campaign-transition stage='
            $afterHoverBegins = Get-CumulativeTraceMatchCount `
                -TraceText $script:storyTrace -Pattern 'hover-wait phase=begin'
            $afterDialogSelections = Get-CumulativeTraceMatchCount `
                -TraceText $script:storyTrace `
                -Pattern 'dialog-action-query selected='
            $afterDialogQueries = Get-CumulativeTraceMatchCount `
                -TraceText $script:storyTrace -Pattern 'dialog-action-query rows='
            # Campaign transitions can publish another blocking completion
            # prompt while the caller is still waiting for the previous
            # query's surrounding sequence to resume. Resolve that newly
            # rendered native query instead of waiting for a hover boundary
            # that cannot occur until it has been answered.
            if ($afterDialogQueries -gt $beforeDialogQueries -and
                    -not (Test-CampaignTransitionPending `
                        -TraceText $script:storyTrace)) {
                $nestedQuery = Get-LatestDialogActionQuery `
                    -TraceText $script:storyTrace
                if ($null -ne $nestedQuery -and
                        $nestedQuery.Rows -ge 1 -and
                        $nestedQuery.PanelX -ge 0) {
                    Write-Output (('nested native dialog query: ' +
                        'depth={0} panel_x={1} row0={2}') -f
                        ($NestedDepth + 1), $nestedQuery.PanelX,
                        $nestedQuery.Row0)
                    Invoke-DialogFirstChoice `
                        -Query $nestedQuery `
                        -NestedDepth ($NestedDepth + 1)
                    $beforeSequenceCommands = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern 'sequence-command code='
                    $beforeCampaignStages = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern '(?m)^campaign-transition stage='
                    $beforeHoverBegins = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern 'hover-wait phase=begin'
                    $beforeDialogQueries = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern 'dialog-action-query rows='
                    $choiceDeadline = (Get-Date).AddSeconds(15)
                    continue
                }
            }
            # A highlighted row is not proof that a choice was accepted. The
            # native script must resume, or a campaign transition must enter
            # its next page. Otherwise repeated clicks can select the same row
            # forever while the test mistakenly reports progress.
            $choiceAdvanced = $afterSequenceCommands -gt $beforeSequenceCommands -or
                $afterCampaignStages -gt $beforeCampaignStages -or
                $afterHoverBegins -gt $beforeHoverBegins
        } while (-not $choiceAdvanced -and (Get-Date) -lt $choiceDeadline)
        if (-not $choiceAdvanced) {
            throw ('story choice did not resume the sequence at ' +
                "panel_x=$($Query.PanelX) row0=$($Query.Row0) " +
                "click=$choiceX,$choiceY")
        }
        # choiceAdvanced is emitted only after the native sequence resumes or
        # enters its next transition page. Wait for a short stable observation
        # window instead of charging every choice page a fixed three seconds.
        $choiceSettleDeadline = (Get-Date).AddSeconds(2)
        $choiceStableState = $null
        $choiceStableSamples = 0
        do {
            Start-Sleep -Milliseconds 50
            $script:storyTrace = [string] (Get-RuntimeTraceText)
            $choiceStableState = '{0}/{1}/{2}/{3}' -f
                (Get-CumulativeTraceMatchCount `
                    -TraceText $script:storyTrace `
                    -Pattern 'sequence-command code='),
                (Get-CumulativeTraceMatchCount `
                    -TraceText $script:storyTrace `
                    -Pattern '(?m)^campaign-transition stage='),
                (Get-CumulativeTraceMatchCount `
                    -TraceText $script:storyTrace `
                    -Pattern 'hover-wait phase=begin'),
                (Get-CumulativeTraceMatchCount `
                    -TraceText $script:storyTrace `
                    -Pattern 'dialog-action-query rows=')
            if ($choiceStableState -eq $script:choiceSettleState) {
                ++$choiceStableSamples
            } else {
                $script:choiceSettleState = $choiceStableState
                $choiceStableSamples = 0
            }
        } while ($choiceStableSamples -lt 4 -and
            (Get-Date) -lt $choiceSettleDeadline)
        $script:consumedDialogQueryCount = Get-CumulativeTraceMatchCount `
            -TraceText $script:storyTrace -Pattern 'dialog-action-query rows='
        Write-Output (('story choice advanced: x={0} y={1} commands={2} ' +
            'selected={3}') -f $choiceX, $choiceY,
            $afterSequenceCommands, $afterDialogSelections)
    }

    [void] (Wait-ForGameState {
        param($windows)
        $windows -match 'id=1027 class=Button .* visible=True'
    } 'the title menu')
    Write-Output 'runtime checkpoint: title menu ready'
    Complete-AcceptancePhase -Name 'title'

    if ($ExerciseApplicationMenuExtensions) {
        $appendDeadline = (Get-Date).AddSeconds(10)
        do {
            if (-not (Get-Process -Id $gameProcessId `
                    -ErrorAction SilentlyContinue)) {
                throw 'game exited before application menu extensions appeared'
            }
            $appendCount = ([regex]::Matches(
                (Get-RuntimeTraceText),
                'amext:append:5')).Count
            if ($appendCount -eq 0) {
                Start-Sleep -Milliseconds 100
            }
        } while ($appendCount -eq 0 -and (Get-Date) -lt $appendDeadline)
        if ($appendCount -eq 0) {
            throw 'production title menu did not append the five speed options'
        }

        $speedSelections = @(
            [ordered] @{ percent = 50; command = 0xC100 },
            [ordered] @{ percent = 100; command = 0xC101 },
            [ordered] @{ percent = 200; command = 0xC102 },
            [ordered] @{ percent = 300; command = 0xC103 },
            [ordered] @{ percent = 500; command = 0xC104 }
        )
        foreach ($selection in $speedSelections) {
            $speedPattern = 'amext:speed:' +
                $selection.percent
            $speedCountBefore = ([regex]::Matches(
                (Get-RuntimeTraceText),
                [regex]::Escape($speedPattern))).Count
            $commandLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0111 `
                -WParam $selection.command)
            if (-not ($commandLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('application menu command failed for ' +
                    "$($selection.percent)%: " + ($commandLines -join '; '))
            }

            $speedDeadline = (Get-Date).AddSeconds(5)
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw ('game exited while selecting ' +
                        "$($selection.percent)% speed")
                }
                $speedCountAfter = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    [regex]::Escape($speedPattern))).Count
                if ($speedCountAfter -eq $speedCountBefore) {
                    Start-Sleep -Milliseconds 100
                }
            } while ($speedCountAfter -eq $speedCountBefore -and
                (Get-Date) -lt $speedDeadline)
            if ($speedCountAfter -eq $speedCountBefore) {
                throw ('application menu did not apply ' +
                    "$($selection.percent)% speed")
            }
            Write-Output ('runtime checkpoint: global speed ' +
                "$($selection.percent)% applied through WM_COMMAND")
        }

        $normalLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0xC101)
        if (-not ($normalLines | Where-Object { "$_" -eq 'sent' })) {
            throw 'application menu did not restore normal speed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after exercising speed commands')

        $editorOpenLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0xC200 `
            -Post)
        if (-not ($editorOpenLines | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class editor command failed: ' +
                ($editorOpenLines -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'class=CaocaoUnitClassEditor .*visible=True'
        } 'the unit-class attack-range editor')

        $editorListCountFile = Join-Path $root `
            'build-win32\background-logs\editor-class-count.txt'
        [void] (& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC201 `
            -Message 0x018B `
            -ResultFile $editorListCountFile `
            -PrintResult)
        $editorListCount = (Get-Content -LiteralPath $editorListCountFile `
            -Raw).Trim()
        if ($editorListCount -ne '53') {
            throw ('unit-class editor did not contain 53 classes: ' +
                $editorListCount)
        }
        $editorRangeCountFile = Join-Path $root `
            'build-win32\background-logs\editor-range-count.txt'
        [void] (& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC202 `
            -Message 0x0146 `
            -ResultFile $editorRangeCountFile `
            -PrintResult)
        $editorRangeCount = (Get-Content -LiteralPath $editorRangeCountFile `
            -Raw).Trim()
        if ($editorRangeCount -ne '16') {
            throw ('unit-class editor did not contain 16 attack-range ' +
                'shapes: ' + $editorRangeCount)
        }

        $selectClass = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC201 `
            -Message 0x0186 `
            -WParam 0)
        if (-not ($selectClass | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class selection failed: ' + ($selectClass -join '; '))
        }
        $classChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 0x0001C201)
        if (-not ($classChanged | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class selection notification failed: ' +
                ($classChanged -join '; '))
        }
        $selectRange = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC202 `
            -Message 0x014E `
            -WParam 15)
        if (-not ($selectRange | Where-Object { "$_" -eq 'sent' })) {
            throw ('attack-range selection failed: ' +
                ($selectRange -join '; '))
        }
        $rangeChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 0x0001C202)
        if (-not ($rangeChanged | Where-Object { "$_" -eq 'sent' })) {
            throw ('attack-range notification failed: ' +
                ($rangeChanged -join '; '))
        }
        $applyEditor = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 1)
        if (-not ($applyEditor | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class editor apply failed: ' +
                ($applyEditor -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            -not ($windows -match 'class=CaocaoUnitClassEditor .*visible=True')
        } 'the unit-class editor to close')
        $editorTrace = Get-RuntimeTraceText
        if ($editorTrace -notmatch 'amext:editor:apply:53' -or
            $editorTrace -notmatch 'amext:editor:class=0:range=15' -or
            $editorTrace -notmatch 'amext:editor:close') {
            throw ('unit-class editor did not apply and read back all 53 ' +
                'class records')
        }
        Write-Output ('runtime checkpoint: unit-class editor applied ' +
            'range 15 to class 0')
        $applicationMenuExtensionsExercised = $true
        $applicationMenuExtensionEvidence = [ordered] @{
            speedOptionCount = 5
            exercisedSpeeds = @(50, 100, 200, 300, 500)
            restoredSpeed = 100
            command = 'WM_COMMAND'
            unitClassEditor = [ordered] @{
                classCount = 53
                attackRangeCount = 16
                editedClass = 0
                appliedAttackRange = 15
            }
        }
        Write-Output 'runtime checkpoint: application menu extensions restored to 1x'
    }

    if ($ExerciseEnvironmentDialog) {
        $environmentOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentOpen | Where-Object { $_ -match '^\d+$' })) {
            throw ('environment-dialog command failed: ' +
                ($environmentOpen -join '; '))
        }
        $environmentWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the environment dialog'
        Write-Output 'runtime checkpoint: environment dialog ready'

        $environmentToggleId = 0x40D
        $environmentStateFile = Join-Path $root `
            'build-win32\background-logs\environment-check-state.txt'
        $environmentOriginal = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        if (-not ($environmentOriginal | Where-Object {
                    $_ -match '^[012]$' })) {
            throw ('environment check state query failed: ' +
                ($environmentOriginal -join '; '))
        }
        $environmentOriginal = [int] ($environmentOriginal |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        $environmentToggle = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F5)
        if (-not ($environmentToggle | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment toggle failed: ' +
                ($environmentToggle -join '; '))
        }
        $environmentExpected = if ($environmentOriginal -eq 0) { 1 } else { 0 }
        $environmentChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentChanged = [int] ($environmentChanged |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentChanged -ne $environmentExpected) {
            throw ('environment control did not toggle: original=' +
                $environmentOriginal + ' current=' + $environmentChanged)
        }
        $environmentApply = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($environmentApply | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment apply failed: ' +
                ($environmentApply -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after applying environment settings')
        $environmentStateApplied = $true
        Write-Output 'runtime checkpoint: environment state applied'

        $environmentReopen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentReopen | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment reopen failed: ' +
                ($environmentReopen -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the reopened environment dialog')
        $environmentPersisted = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentPersisted = [int] ($environmentPersisted |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentPersisted -ne $environmentExpected) {
            throw ('environment state was not applied: expected=' +
                $environmentExpected + ' current=' + $environmentPersisted)
        }
        $environmentRestoreToggle = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F5)
        if (-not ($environmentRestoreToggle | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment restore toggle failed: ' +
                ($environmentRestoreToggle -join '; '))
        }
        $environmentRestoreApply = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($environmentRestoreApply | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment restore apply failed: ' +
                ($environmentRestoreApply -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after restoring environment settings')
        $environmentStateRestored = $true
        Write-Output 'runtime checkpoint: environment state restored'

        $environmentFinalOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentFinalOpen | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('final environment open failed: ' +
                ($environmentFinalOpen -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the final environment dialog')
        $environmentFinalState = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentFinalState = [int] ($environmentFinalState |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentFinalState -ne $environmentOriginal) {
            throw ('environment state was not restored: expected=' +
                $environmentOriginal + ' current=' + $environmentFinalState)
        }
        $environmentCancel = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 2 `
            -Message 0x00F5)
        if (-not ($environmentCancel | Where-Object { $_ -match '^\d+$' })) {
            throw ('environment-dialog cancel failed: ' +
                ($environmentCancel -join '; '))
        }
        $environmentReturn = Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after closing the environment dialog'
        if ($environmentReturn -notmatch 'id=1027 class=Button .* visible=True') {
            throw 'title menu did not return after the environment dialog closed'
        }
        $environmentDialogExercised = $true
        Write-Output 'runtime checkpoint: environment dialog closed and title restored'
    }

    if ($ExerciseLoadProgressDialog -or $ExerciseLoadGame) {
        # 0x0041C069 handles title button 0x0404 by ending the title modal
        # dialog before 0x0041BF67 dispatches the load dialog. Command 102
        # opens the list but leaves the title modal in place, so it cannot
        # validate the post-confirmation return to the startup loop.
        $loadOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1028 `
            -Message 0x00F5)
        if (-not ($loadOpen | Where-Object { $_ -match '^\d+$' })) {
            throw ('load-progress command failed: ' + ($loadOpen -join '; '))
        }
        $loadWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the load-progress dialog'
        if ($loadWindows -notmatch
                'id=1487[^\r\n]*items=10') {
            throw 'load-progress dialog did not expose 10 list rows'
        }
        $loadProgressDialogExercised = $true
        Write-Output 'runtime checkpoint: load-progress dialog exposed 10 rows'

        if ($ExerciseLoadGame) {
            # Cross-process custom WM_NOTIFY is rejected by USER32. The
            # trace-only in-process hook submits the same native notification
            # from the game thread for the selected save row.
            & $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0804C `
                -WParam $LoadSlotIndex `
                -Post
            $confirmWindows = Wait-ForGameState {
                param($windows)
                $windows -match 'id=6 class=Button title=.* visible=True'
            } 'the native load confirmation dialog'
            Write-Output 'runtime checkpoint: native load confirmation opened'

            $beforeLoadTrace = Get-RuntimeTraceText
            $beforeLoadRenderUnits = Get-CumulativeTraceMatchCount `
                -TraceText $beforeLoadTrace -Pattern 'render-map-unit ' `
                -Key 'render-map-unit'
            $beforeLoadSequenceCommands = Get-CumulativeTraceMatchCount `
                -TraceText $beforeLoadTrace `
                -Pattern 'sequence-command code=' `
                -Key 'sequence-command'
            $confirmLoad = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 6 `
                -Message 0x00F5)
            if (-not ($confirmLoad | Where-Object { $_ -match '^\d+$' })) {
                throw ('load confirmation failed: ' +
                    ($confirmLoad -join '; '))
            }
            $loadedWindows = Wait-ForLoadedCheckpoint {
                param($windows)
                $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                    $windows -notmatch 'id=1027 class=Button .* visible=True' -and
                    $windows -match 'window=\d+ class=三国志曹操传 .* visible=True'
            } ('the loaded stage after accepting save slot ' +
                ($LoadSlotIndex + 1))
            if ($LoadedCheckpointOnly) {
                # A checkpoint gate validates only what the save load itself
                # restored. Do not invent map or story input just to reach a
                # later battle phase; that would test the harness instead of
                # the loaded state and can start an unrelated script branch.
                $loadedCheckpointStarted = Get-Date
                $checkpointDeadline = $loadedCheckpointStarted.AddSeconds(10)
                $loadedStableSamples = 0
                $loadedProgressObserved = $false
                $loadedWindows = ''
                $loadedCommandPrefix = [int[]] @()
                do {
                    Start-Sleep -Milliseconds 100
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw ('game exited while stabilizing save slot {0}' -f
                            ($LoadSlotIndex + 1))
                    }
                    $loadedTrace = Get-RuntimeTraceText
                    $loadedCommandPrefix =
                        Get-LoadedSequenceCommandPrefix $loadedTrace
                    $loadedProgressObserved = (
                        (Get-CumulativeTraceMatchCount `
                            -TraceText $loadedTrace `
                            -Pattern 'render-map-unit ' `
                            -Key 'render-map-unit') -gt
                                $beforeLoadRenderUnits) -or
                        ((Get-CumulativeTraceMatchCount `
                            -TraceText $loadedTrace `
                            -Pattern 'sequence-command code=' `
                            -Key 'sequence-command') -gt
                                $beforeLoadSequenceCommands)
                    $loadedWindows = Get-GameWindows
                    $loadedDetailHandle =
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $loadedWindows -ControlId 1027
                    if ($loadedDetailHandle -ne 0) {
                        $loadedCloseLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1027 `
                            -WindowHandle $loadedDetailHandle `
                            -Message 0x00F5 `
                            -Activate)
                        if (-not ($loadedCloseLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('loaded checkpoint detail dismissal failed: ' +
                                ($loadedCloseLines -join '; '))
                        }
                        $loadedStableSamples = 0
                        continue
                    }
                    if ($loadedTrace -match 'native-exception code=') {
                        throw ('save slot {0} raised a native exception' -f
                            ($LoadSlotIndex + 1))
                    }
                    $loadedMenusVisible = $loadedWindows -match
                        'id=1487 class=SysListView32 .* visible=True|' +
                        'id=1027 class=Button .* visible=True'
                    $loadedPrefixMatches = if (
                            $expectedLoadedCommands.Count -eq 0) {
                        $true
                    } else {
                        Test-LoadedSequenceCommandPrefix `
                            -Actual $loadedCommandPrefix `
                            -Expected $expectedLoadedCommands
                    }
                    $stableDelaySeconds = if (
                            $expectedLoadedCommands.Count -eq 0) {
                        2.0
                    } else {
                        0.25
                    }
                    if ($loadedMenusVisible -and
                            ((Get-Date) - $loadedCheckpointStarted).TotalSeconds -ge 2) {
                        $loadedStableSamples = 0
                    } elseif (-not $loadedMenusVisible -and
                            $loadedPrefixMatches -and
                            $loadedProgressObserved -and
                            ((Get-Date) - $loadedCheckpointStarted).TotalSeconds -ge
                                $stableDelaySeconds) {
                        ++$loadedStableSamples
                    } else {
                        $loadedStableSamples = 0
                    }
                } while ($loadedStableSamples -lt 4 -and
                    (Get-Date) -lt $checkpointDeadline)
                if ($loadedStableSamples -lt 4) {
                    $loadedVisibleWindows = [string]::Join('; ', @(
                        [regex]::Matches(
                            $loadedWindows,
                            'window=\d+ class=(?<class>[^ ]+) title=(?<title>[^\r\n]*) visible=True') |
                            ForEach-Object {
                                '{0}:{1}' -f $_.Groups['class'].Value,
                                $_.Groups['title'].Value
                            }))
                    $actualPrefix = if ($loadedCommandPrefix.Count -eq 0) {
                        '<none>'
                    } else {
                        $loadedCommandPrefix -join ','
                    }
                    $expectedPrefix = if ($expectedLoadedCommands.Count -eq 0) {
                        '<not asserted>'
                    } else {
                        $expectedLoadedCommands -join ','
                    }
                    throw (('save slot {0} did not reach the expected loaded ' +
                        'checkpoint; visible={1}; command-prefix actual=[{2}] ' +
                        'expected=[{3}]') -f ($LoadSlotIndex + 1),
                        $loadedVisibleWindows, $actualPrefix, $expectedPrefix)
                }
                $loadedStableMilliseconds = [int] [Math]::Round(
                    ((Get-Date) - $loadedCheckpointStarted).TotalMilliseconds)
                $loadedRenderUnits = Get-CumulativeTraceMatchCount `
                    -TraceText $loadedTrace -Pattern 'render-map-unit ' `
                    -Key 'render-map-unit'
                $loadedSequenceCommands = Get-CumulativeTraceMatchCount `
                    -TraceText $loadedTrace `
                    -Pattern 'sequence-command code=' `
                    -Key 'sequence-command'
                $loadedRenderedCount = $loadedRenderUnits -
                    $beforeLoadRenderUnits
                $loadedSequenceCount = $loadedSequenceCommands -
                    $beforeLoadSequenceCommands
                $loadedSequenceRecord = [regex]::Match(
                    $loadedTrace,
                    '(?m)^sequence-refresh-loaded .* result=1 .*$').Value
                # A save may resume before unit placement has happened (for
                # example, on a pre-battle script page).  In that case the
                # script progress is the native checkpoint evidence; requiring
                # map sprites here reports a false failure and cannot be fixed
                # by advancing dialogue because this gate must not inject
                # input.  A save that should already be on a map must still
                # render at least one unit.
                if ($loadedRenderedCount -le 0 -and
                        $loadedSequenceCount -le 0 -and
                        [string]::IsNullOrEmpty($loadedSequenceRecord)) {
                    throw (('save slot {0} restored neither map units nor ' +
                        'sequence progress; this is not a loaded checkpoint') `
                            -f ($LoadSlotIndex + 1))
                }
                $loadedCheckpointEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'loaded-state-stable'
                    loadSlotIndex = $LoadSlotIndex
                    mapUnitsRendered = $loadedRenderedCount
                    sequenceCommandsExecuted = $loadedSequenceCount
                    sequenceRecordLoaded = -not [string]::IsNullOrEmpty(
                        $loadedSequenceRecord)
                    resumedStorySequence = $loadedSequenceCount -gt 0
                    restoredCommandPrefix = $loadedCommandPrefix
                    expectedCommandPrefix = $expectedLoadedCommands
                    mainWindowVisible = [bool] ($loadedWindows -match
                        'window=\d+ class=三国志曹操传 .* visible=True')
                    stableMilliseconds = $loadedStableMilliseconds
                    startedAtUtc = $loadedCheckpointStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
                }
            } else {
                $loadedRenderDeadline = (Get-Date).AddSeconds(15)
                do {
                    Start-Sleep -Milliseconds 100
                    $loadedTrace = Get-RuntimeTraceText
                    $loadedRenderUnits = Get-CumulativeTraceMatchCount `
                        -TraceText $loadedTrace `
                        -Pattern 'render-map-unit ' `
                        -Key 'render-map-unit'
                    $loadedSequenceCommands =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $loadedTrace `
                            -Pattern 'sequence-command code=' `
                            -Key 'sequence-command'
                    if ($loadedRenderUnits -gt $beforeLoadRenderUnits -or
                            $loadedSequenceCommands -gt
                                $beforeLoadSequenceCommands) {
                        break
                    }
                } while ((Get-Date) -lt $loadedRenderDeadline)
                if ($loadedRenderUnits -le $beforeLoadRenderUnits -and
                        $loadedSequenceCommands -le
                            $beforeLoadSequenceCommands) {
                    throw (('save slot {0} closed the menus but rendered no ' +
                        'map units or resumed its story sequence') -f
                        ($LoadSlotIndex + 1))
                }
            }
            $loadGameExercised = $true
            Write-Output ('runtime checkpoint: save slot {0} loaded and title menu closed' -f
                ($LoadSlotIndex + 1))
        } else {
            $loadCancel = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 2 `
                -Message 0x00F5)
            if (-not ($loadCancel | Where-Object { $_ -match '^\d+$' })) {
                throw ('load-progress cancel failed: ' + ($loadCancel -join '; '))
            }
            $loadReturn = Wait-ForGameState {
                param($windows)
                $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                    $windows -match 'id=1027 class=Button .* visible=True'
            } 'the title menu after closing the load-progress dialog'
            Write-Output 'runtime checkpoint: load-progress dialog closed and title restored'
        }
    }

    if ($ExerciseLoadGame -and -not $loadGameExercised) {
        throw 'load-game gate completed without loading a save slot'
    }

    if ($ExerciseSaveGame) {
        $saveSlotIndex = 0
        $saveArtifactNames = @('Sv00d.e5s', 'Sv00e.e5s', 'Sv00s.e5s')
        $saveArtifactsBefore = @{}
        $sourceSaveArtifactsBefore = @{}
        foreach ($artifactName in $saveArtifactNames) {
            $workArtifact = Join-Path $nativeDirectoryPath $artifactName
            $sourceArtifact = Join-Path $sourceNativeDirectoryPath $artifactName
            if (-not (Test-Path -LiteralPath $workArtifact) -or
                    -not (Test-Path -LiteralPath $sourceArtifact)) {
                throw 'save round-trip artifact missing'
            }
            $saveArtifactsBefore[$artifactName] = [pscustomobject] @{
                LastWriteTimeUtc = (Get-Item -LiteralPath $workArtifact).LastWriteTimeUtc
                Sha256 = (Get-FileHash -LiteralPath $workArtifact -Algorithm SHA256).Hash
            }
            $sourceSaveArtifactsBefore[$artifactName] =
                (Get-FileHash -LiteralPath $sourceArtifact -Algorithm SHA256).Hash
        }
        $saveCommand = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x0065 `
            -Post)
        if (-not ($saveCommand | Where-Object { $_ -eq 'sent' })) {
            throw 'save-progress command failed'
        }
        $saveWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the save-progress dialog'
        if ($saveWindows -notmatch 'id=1487[^\r\n]*items=10') {
            throw 'save-progress dialog did not expose 10 list rows'
        }
        Write-Output 'runtime checkpoint: save-progress dialog exposed 10 rows'

        & $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $saveSlotIndex `
            -Post
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the native save confirmation dialog')
        Write-Output 'runtime checkpoint: native save confirmation opened'

        $confirmSave = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmSave | Where-Object { $_ -match '^\d+$' })) {
            throw 'save confirmation failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1 class=Button .* visible=True'
        } 'the native saved-notice dialog')
        Write-Output 'runtime checkpoint: native saved-notice dialog opened'
        $dismissSavedNotice = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($dismissSavedNotice | Where-Object { $_ -match '^\d+$' })) {
            throw 'saved-notice dismissal failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'class=HexMapName title='
        } 'the loaded stage after saving')
        $saveArtifactsAfter = @{}
        foreach ($artifactName in $saveArtifactNames) {
            $workArtifact = Join-Path $nativeDirectoryPath $artifactName
            $sourceArtifact = Join-Path $sourceNativeDirectoryPath $artifactName
            $workItem = Get-Item -LiteralPath $workArtifact
            $afterHash = (Get-FileHash -LiteralPath $workArtifact `
                -Algorithm SHA256).Hash
            if ($workItem.LastWriteTimeUtc -le
                    $saveArtifactsBefore[$artifactName].LastWriteTimeUtc) {
                throw 'save artifact was not written'
            }
            $sourceHash = (Get-FileHash -LiteralPath $sourceArtifact `
                -Algorithm SHA256).Hash
            if ($sourceHash -ne $sourceSaveArtifactsBefore[$artifactName]) {
                throw 'save modified a source artifact'
            }
            $saveArtifactsAfter[$artifactName] = [pscustomobject] @{
                LastWriteTimeUtc = $workItem.LastWriteTimeUtc
                Sha256 = $afterHash
            }
        }
        Write-Output 'runtime checkpoint: isolated save artifacts written'

        $loadSavedCommand = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x0066 `
            -Post)
        if (-not ($loadSavedCommand | Where-Object { $_ -eq 'sent' })) {
            throw 'saved-slot load command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487[^\r\n]*items=10'
        } 'the load dialog for the saved slot')
        & $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $saveSlotIndex `
            -Post
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the saved-slot load confirmation')
        $confirmReload = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmReload | Where-Object { $_ -match '^\d+$' })) {
            throw 'saved-slot reload failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'class=HexMapName title='
        } 'the stage after reloading the saved slot')
        $saveGameExercised = $true
        Write-Output 'runtime checkpoint: isolated save round-trip reloaded the stage'
    }

    if ($ExerciseSaveGame -and -not $saveGameExercised) {
        throw 'save-game gate completed without a verified round-trip'
    }

    if ($ExerciseInformationMenus) {
        $informationCommand = 0x0069
        $informationDialogTitle = -join [char[]] @(
            0x90E8, 0x961F, 0x60C5, 0x62A5, 0x4E00, 0x89C8)
        $informationCommandLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam $informationCommand `
            -Post)
        if (-not ($informationCommandLines | Where-Object { $_ -eq 'sent' })) {
            throw 'information-menu command failed'
        }
        $informationWindows = Wait-ForGameState {
            param($windows)
            $windows -match ('class=#32770 title=' +
                [regex]::Escape($informationDialogTitle) +
                ' .*visible=True') -and
                $windows -match 'id=1026 class=SysListView32 title=List2 .* items=[1-9][0-9]*' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the information menu dialog'
        Write-Output 'runtime checkpoint: information menu dialog opened'
        $closeInformationMenu = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 2 `
            -Message 0x00F5)
        if (-not ($closeInformationMenu | Where-Object { $_ -match '^\d+$' })) {
            throw 'information menu did not close'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch ('class=#32770 title=' +
                [regex]::Escape($informationDialogTitle) +
                ' .*visible=True') -and
                $windows -match 'class=HexMapName title='
        } 'the stage after closing the information menu')
        Write-Output 'runtime checkpoint: information menu closed and stage restored'

        $itemListTitle = -join [char[]] @(
            0x9053, 0x5177, 0x4E00, 0x89C8)
        $terrainInfoTitle = -join [char[]] @(
            0x5730, 0x5F62, 0x60C5, 0x62A5, 0x4E00, 0x89C8)
        $treasureTitle = -join [char[]] @(
            0x5B9D, 0x7269, 0x56FE, 0x9274)
        $versionTitle = -join [char[]] @(
            0x7248, 0x672C, 0x60C5, 0x62A5)
        $victoryTitle = -join [char[]] @(0x80DC, 0x5229, 0x6761, 0x4EF6)
        $battleMiniMapTitle = -join [char[]] @(
            0x6218, 0x573A, 0x7F29, 0x5C0F, 0x56FE)
        $copyright = 'Copyright (C)  ' + (-join [char[]] @(
            0x682A, 0x5F0F, 0x4F1A, 0x793E)) + ' ' +
            (-join [char[]] @(0x5149, 0x8363)) + ' 1998,1999'
        $informationDialogs = @(
            [ordered] @{
                command = 0x69
                title = $informationDialogTitle
                closeControlId = 2
                listControlId = 1026
                listItemCount = 5
            },
            [ordered] @{
                command = 0x9CD3
                title = $itemListTitle
                closeControlId = 2
                listControlId = 1457
            },
            [ordered] @{
                command = 0x9CD6
                title = $terrainInfoTitle
                closeControlId = 2
                listControlId = 1026
            },
            [ordered] @{
                command = 0x9CD7
                title = $treasureTitle
                closeControlId = 2
                staticControlId = 1437
            },
            [ordered] @{
                command = 0x9C89
                title = $versionTitle
                closeControlId = 2
                copyright = $copyright
            },
            [ordered] @{
                command = 0x6A
                title = $victoryTitle
                closeControlId = 1
                staticControlId = 1332
            }
        )

        foreach ($dialog in $informationDialogs[1..($informationDialogs.Count - 1)]) {
            $required = '(?s)'
            $required += '(?=.*id=' + [string] $dialog.closeControlId +
                ' class=Button [^\r\n]*visible=True)'
            if ($dialog.Contains('listControlId')) {
                $required += '(?=.*id=' + [string] $dialog.listControlId +
                    ' class=SysListView32 [^\r\n]*visible=True)'
            }
            if ($dialog.Contains('staticControlId')) {
                $required += '(?=.*id=' + [string] $dialog.staticControlId +
                    ' class=Static )'
            }
            if ($dialog.Contains('copyright')) {
                $required += '(?=.*title=' +
                    [regex]::Escape($dialog.copyright) + ')'
            }
            [void] (Invoke-NativeCommandDialog `
                -Command $dialog.command `
                -DialogTitle $dialog.title `
                -CloseControlId $dialog.closeControlId `
                -RequiredPattern $required `
                -Description ([string] $dialog.title))
        }

        $showMiniMap = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x006C `
            -Post)
        if (-not ($showMiniMap | Where-Object { $_ -eq 'sent' })) {
            throw 'battle minimap show command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match ('class=SmallMap title=' +
                [regex]::Escape($battleMiniMapTitle) + ' visible=True')
        } 'the battle minimap shown')
        $repeatMiniMap = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x006C `
            -Post)
        if (-not ($repeatMiniMap | Where-Object { $_ -eq 'sent' })) {
            throw 'battle minimap repeat command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match ('class=SmallMap title=' +
                [regex]::Escape($battleMiniMapTitle) + ' visible=True')
        } 'the battle minimap after the repeat command')
        Write-Output 'runtime checkpoint: battle minimap shown and repeat command kept it visible'

        $informationMenuEvidence = [ordered] @{
            dialogs = $informationDialogs
            battleMinimapShown = $true
            battleMinimapRepeatKeptVisible = $true
            mainDialogListItems = 5
        }
        $informationMenusExercised = 7
    }

    function Enable-PlaythroughFiveTimesSpeed {
        $speedBefore = ([regex]::Matches(
            (Get-RuntimeTraceText),
            [regex]::Escape('amext:speed:500'))).Count
        $speedLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0xC104 `
            -Post)
        if (-not ($speedLines | Where-Object { $_ -eq 'sent' })) {
            throw ('playthrough speed command failed: ' +
                ($speedLines -join '; '))
        }
        $speedDeadline = (Get-Date).AddSeconds(5)
        do {
            Start-Sleep -Milliseconds 100
            $speedAfter = ([regex]::Matches(
                (Get-RuntimeTraceText),
                [regex]::Escape('amext:speed:500'))).Count
        } while ($speedAfter -eq $speedBefore -and
            (Get-Date) -lt $speedDeadline)
        if ($speedAfter -eq $speedBefore) {
            throw 'playthrough could not enable native 5x speed'
        }
        Write-Output 'runtime checkpoint: native 5x speed enabled'
    }

    if ($ExercisePlaythrough -or $ExerciseLoadedBattle) {
        # Apply acceleration before the opening story. Waiting until the first
        # battle made every scripted scene play at normal speed.
        Enable-PlaythroughFiveTimesSpeed
    }

    if (-not $ExerciseLoadGame -or $ExerciseLoadedBattle) {
    if (-not $ExerciseLoadedBattle) {
    $invokeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 1027 `
        -Message 0x00F5)
    if (-not ($invokeLines | Where-Object { "$_" -match '^\d+$' })) {
        throw "start-new-game command failed: $($invokeLines -join '; ')"
    }
    Write-Output 'runtime checkpoint: start-new-game command sent'

    $stageWindows = Wait-ForGameState {
        param($windows)
        $windows -notmatch 'id=1027 class=Button .* visible=True' -and
            $windows -match 'class=HexTurnName title= visible=True'
    } 'the first stage after starting a new game'
    Write-Output 'runtime checkpoint: first stage ready'
    Complete-AcceptancePhase -Name 'stage-entry'

    $musicProcesses = @(Get-MusicHelperProcesses)
    if ($musicProcesses.Count -ne 0) {
        throw 'muted runtime started Mp3SERV.DAT'
    }

    $audioResult = (& $audioMuter `
        -ProcessId $gameProcessId `
        -WaitSeconds 2 `
        -AllowNoSession | Out-String)
    if ($LASTEXITCODE -ne 0 -or
            $audioResult -notmatch 'No active audio session|Muted [1-9]') {
        throw "audio mute verification failed: $audioResult"
    }

    $stageVisible = $stageWindows -match 'class=HexTurnName title= visible=True'
    if (-not $stageVisible) {
        throw 'first-stage turn display is not visible'
    }
    }

    if ($ExercisePlaythrough -or $ExerciseLoadedBattle) {
        # Reassert acceleration after stage entry in case the native stage
        # transition restored a previous speed selection.
        Enable-PlaythroughFiveTimesSpeed
    }

    function Save-PlaythroughBattleCheckpoint {
        param([ValidateRange(0, 9)] [int] $SlotIndex = 0)
        $artifactNames = @(@('d', 'e', 's') | ForEach-Object {
            'Sv{0:d2}{1}.e5s' -f $SlotIndex, $_
        })
        $before = @{}
        foreach ($artifactName in $artifactNames) {
            $artifactPath = Join-Path $nativeDirectoryPath $artifactName
            if (-not (Test-Path -LiteralPath $artifactPath)) {
                throw ('battle-checkpoint save artifact missing: ' + $artifactName)
            }
            $before[$artifactName] = [pscustomobject] @{
                LastWriteTimeUtc = (Get-Item -LiteralPath $artifactPath).LastWriteTimeUtc
                Sha256 = (Get-FileHash -LiteralPath $artifactPath -Algorithm SHA256).Hash
            }
        }
        $saveCommand = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x0065 `
            -Post)
        if (-not ($saveCommand | Where-Object { $_ -eq 'sent' })) {
            throw 'battle-checkpoint save command failed'
        }
        $saveWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the battle-checkpoint save dialog'
        if ($saveWindows -notmatch 'id=1487[^\r\n]*items=10') {
            throw 'battle-checkpoint save dialog did not expose 10 rows'
        }
        $selectSlot = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $SlotIndex `
            -Post)
        if (-not ($selectSlot | Where-Object { $_ -eq 'sent' })) {
            throw 'battle-checkpoint slot selection failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the battle-checkpoint save confirmation')
        $confirmSave = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmSave | Where-Object { $_ -match '^\d+$' })) {
            throw 'battle-checkpoint save confirmation failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1 class=Button .* visible=True'
        } 'the battle-checkpoint saved notice')
        $dismissNotice = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($dismissNotice | Where-Object { $_ -match '^\d+$' })) {
            throw 'battle-checkpoint saved notice dismissal failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'class=HexMapName title='
        } 'the battle after saving its checkpoint')
        $artifacts = [ordered] @{}
        foreach ($artifactName in $artifactNames) {
            $artifactPath = Join-Path $nativeDirectoryPath $artifactName
            $item = Get-Item -LiteralPath $artifactPath
            $afterHash = (Get-FileHash -LiteralPath $artifactPath `
                -Algorithm SHA256).Hash
            if ($item.LastWriteTimeUtc -le
                    $before[$artifactName].LastWriteTimeUtc) {
                throw ('battle-checkpoint artifact was not written: ' +
                    $artifactName)
            }
            $artifacts[$artifactName] = $afterHash
        }
        return ,([ordered] @{
            slotIndex = $SlotIndex
            nativeDirectory = $nativeDirectoryPath
            workingDirectory = $workingDirectoryPath
            artifacts = $artifacts
        })
    }

    function Get-VictoryEdgeGameplayProgressFingerprint {
        param([Parameter(Mandatory = $true)] [string] $TraceText)
        $progressPatterns = @(
            'battle-active-round enter',
            'battle-initial-candidate unit=',
            'battle-active-candidate unit=',
            'battle-unit-action end unit=',
            'hover-wait phase=',
            'sequence-control-result result=',
            'battle-phase-state event='
        )
        return (@($progressPatterns | ForEach-Object {
            [regex]::Matches($TraceText, $_).Count
        }) -join ':')
    }

    function Save-VictoryEdgeCheckpointAfterDefeat {
        param(
            [Parameter(Mandatory = $true)] [int] $DefeatedUnit,
            [Parameter(Mandatory = $true)] [int] $Attacker,
            [ValidateSet('objective-defeat', 'low-hp-before-final-hit')]
            [string] $Trigger = 'objective-defeat',
            [int] $RemainingObjectiveHp = -1
        )
        if (-not $CaptureVictoryEdgeCheckpointOnly) {
            return $false
        }
        if ($victoryEdgeCheckpointCaptured) {
            if ($null -eq $victoryEdgeCheckpointEvidence) {
                throw 'victory-edge checkpoint flag was set without evidence'
            }
            return $true
        }
        if ($Trigger -eq 'objective-defeat' -and (
                $objectiveUnitSlots -notcontains $DefeatedUnit -or
                $objectiveUnitSlots.Count -le 1)) {
            throw ('victory-edge checkpoint cannot start from defeated={0}; ' +
                'objective={1}' -f $DefeatedUnit,
                ($objectiveUnitSlots -join ','))
        }
        Write-Output (('victory-edge capture: trigger={0} unit={1} ' +
            'attacker={2} hp={3}; waiting for stable native input') -f
            $Trigger, $DefeatedUnit, $Attacker, $RemainingObjectiveHp)
        # A lethal action can end the player's active round immediately. The
        # native action marker therefore appears before the round transition,
        # post-hit hover waits and next input candidate. Saving at a fixed
        # delay captured the transition instead of a replayable player state,
        # while allowing the driver to continue could defeat the last target.
        # Wait for the input state itself and fail this gate rather than issue
        # another battle command when that state does not arrive.
        $deadline = (Get-Date).AddSeconds(15)
        $diagnostic = 'no post-action trace'
        $inputReady = $false
        $saveReady = $false
        do {
            Start-Sleep -Milliseconds 100
            $trace = [string] (Get-RuntimeTraceText)
            $actionEndText = 'battle-unit-action end unit={0} result=' -f $Attacker
            $lastActionEnd = $trace.LastIndexOf(
                $actionEndText, [StringComparison]::Ordinal)
            $lastActiveRound = $trace.LastIndexOf(
                'battle-active-round enter', [StringComparison]::Ordinal)
            $lastCandidateCountAt = $trace.LastIndexOf(
                'battle-active-candidate-count value=',
                [StringComparison]::Ordinal)
            $lastCandidateCount = 0
            if ($lastCandidateCountAt -ge 0) {
                $candidateMatch = [regex]::Match(
                    $trace.Substring($lastCandidateCountAt),
                    '^battle-active-candidate-count value=(?<count>\d+)\r?$',
                    [Text.RegularExpressions.RegexOptions]::Multiline)
                if ($candidateMatch.Success) {
                    $lastCandidateCount =
                        [int] $candidateMatch.Groups['count'].Value
                }
            }
            $inputReady = $lastActionEnd -ge 0 -and (
                $lastActiveRound -gt $lastActionEnd -or
                ($lastCandidateCountAt -gt $lastActionEnd -and
                    $lastCandidateCount -gt 0))
            $windows = Get-GameWindows
            $actionMenuVisible = $windows -match
                'id=1287 class=Button .* visible=True'
            # The main game frame itself is class #32770. Matching that class
            # alone treats the always-visible application window as a modal
            # and prevents every settled checkpoint from being saved.
            $openDialog = Get-OpenReadableDialogDescriptor
            $unitInfoDialog = Get-VisibleUnitInformationDialogHandle `
                -Windows $windows
            $blockingModalVisible = $null -ne $openDialog -or
                $unitInfoDialog -ne 0
            $blockingTemplate = if ($null -eq $openDialog) {
                'none'
            } else {
                '0x{0:X}' -f [int] $openDialog.Template
            }
            $diagnostic = ('actionEnd={0} activeRound={1} ' +
                'candidateAt={2} candidates={3} menu={4} modal={5} ' +
                'template={6}') -f
                $lastActionEnd, $lastActiveRound, $lastCandidateCountAt,
                $lastCandidateCount, $actionMenuVisible, $blockingModalVisible,
                $blockingTemplate
            if (-not $inputReady -or $actionMenuVisible -or
                    $blockingModalVisible) {
                continue
            }
            # Require the same idle input state on two observations so a
            # window-list race cannot save during the final transition frame.
            Start-Sleep -Milliseconds 500
            $settledWindows = Get-GameWindows
            $settledDialog = Get-OpenReadableDialogDescriptor
            $settledUnitInfo = Get-VisibleUnitInformationDialogHandle `
                -Windows $settledWindows
            if ($settledWindows -match 'id=1287 class=Button .* visible=True' -or
                    $null -ne $settledDialog -or $settledUnitInfo -ne 0) {
                continue
            }

            $snapshots = Get-LatestUnitStatuses
            $defeated = @($objectiveUnitSlots | Where-Object {
                $objectiveUnit = [int] $_
                $snapshot = $snapshots[$objectiveUnit]
                $script:playthroughDefeatedEnemies.Contains($objectiveUnit) -or
                    ($null -ne $snapshot -and $snapshot.Hp -le 0)
            })
            $remaining = @($objectiveUnitSlots | Where-Object {
                $defeated -notcontains [int] $_
            })
            if ($defeated.Count -eq 0 -or $remaining.Count -eq 0) {
                throw ('victory-edge checkpoint objective state is invalid: ' +
                    'defeated={0} remaining={1}' -f
                    ($defeated -join ','), ($remaining -join ','))
            }
            $saveReady = $true
            break
        } while ((Get-Date) -lt $deadline)
        if (-not $saveReady) {
            throw ('victory-edge checkpoint did not resume stable battle ' +
                'input after action on unit {0}: {1}' -f
                $DefeatedUnit, $diagnostic)
        }
        $evidence = Save-PlaythroughBattleCheckpoint -SlotIndex 0
        $evidence.Add('remainingObjectiveUnits', $remaining)
        $evidence.Add('defeatedObjectiveUnits', $defeated)
        $evidence.Add('captureTrigger', $Trigger)
        if ($RemainingObjectiveHp -ge 0) {
            $evidence.Add('remainingObjectiveHp', $RemainingObjectiveHp)
        }
        $evidence.Add('settleSaveCount', 1)
        $evidence.Add('postSaveQuietMilliseconds', 500)
        $evidence.Add('gameplayProgressStable', $true)
        $script:victoryEdgeCheckpointEvidence = $evidence
        $script:victoryEdgeCheckpointCaptured = $true
        $script:victoryEdgeCheckpointPending = $false
        Write-Output (('victory-edge checkpoint: remaining={0} ' +
            'defeated={1} native-directory={2}') -f
            ($remaining -join ','), ($defeated -join ','),
            $evidence.nativeDirectory)
        return $true
    }

    function Save-VictoryEdgeCheckpointForAttack {
        param([Parameter(Mandatory = $true)] $Attack)

        if (-not $CaptureVictoryEdgeCheckpointOnly) { return $false }
        if ([int] $Attack.After -eq 0) {
            # A threshold checkpoint is taken before the last objective dies.
            # Once that unit is gone the useful replay edge has been lost.
            if ($CaptureVictoryEdgeCheckpointHPThreshold -gt 0) {
                return $false
            }
            return Save-VictoryEdgeCheckpointAfterDefeat `
                -DefeatedUnit ([int] $Attack.Target) `
                -Attacker ([int] $Attack.Attacker)
        }
        if ($CaptureVictoryEdgeCheckpointHPThreshold -le 0 -or
                $objectiveUnitSlots -notcontains [int] $Attack.Target -or
                [int] $Attack.After -gt
                    $CaptureVictoryEdgeCheckpointHPThreshold) {
            return $false
        }
        return Save-VictoryEdgeCheckpointAfterDefeat `
            -DefeatedUnit ([int] $Attack.Target) `
            -Attacker ([int] $Attack.Attacker) `
            -Trigger 'low-hp-before-final-hit' `
            -RemainingObjectiveHp ([int] $Attack.After)
    }

    if ($ExerciseStory) {
        $storyDeadline = (Get-Date).AddSeconds($TimeoutSeconds)
        $storyTrace = ''
        do {
            if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                throw 'game exited while waiting for story interaction'
            }
            $storyTrace = Get-RuntimeTraceText
            if ($storyTrace -match 'hover-wait phase=begin') { break }
            Start-Sleep -Milliseconds 200
        } while ((Get-Date) -lt $storyDeadline)
        if ($storyTrace -notmatch 'hover-wait phase=begin') {
            throw 'timed out waiting for the first story interaction'
        }

        $storyChoiceCount = 0
        $storyTerminalReached = $false
        $script:consumedDialogQueryCount = 0
        for ($storyClick = 1; $storyClick -le $StoryClicks; ++$storyClick) {
            $storyUnexpectedDialogDismissals = 0
            if ($env:CAOCAO_GATE_PAUSE_BEFORE_STORY_CLICK -and
                    [int] $env:CAOCAO_GATE_PAUSE_BEFORE_STORY_CLICK -eq
                    $storyClick) {
                $pauseSeconds = if ($env:CAOCAO_GATE_PRE_CLICK_PAUSE_SECONDS) {
                    [int] $env:CAOCAO_GATE_PRE_CLICK_PAUSE_SECONDS
                } else {
                    60
                }
                Write-Output ('story pre-click pause: click={0} pid={1} seconds={2}' -f
                    $storyClick, $gameProcessId, $pauseSeconds)
                Start-Sleep -Seconds $pauseSeconds
            }
            $beforeBegin = Get-CumulativeTraceMatchCount `
                -TraceText $storyTrace -Pattern 'hover-wait phase=begin'
            $beforeComplete = Get-CumulativeTraceMatchCount `
                -TraceText $storyTrace -Pattern 'hover-wait phase=complete'
            $beforeDialogQueries = Get-CumulativeTraceMatchCount `
                -TraceText $storyTrace -Pattern 'dialog-action-query rows='
            $preClickDeadline = (Get-Date).AddSeconds(30)
            $preClickChoice = $null
            $preClickTransitionQuery = $null
            do {
                if ($beforeBegin -gt $beforeComplete) { break }
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited while waiting for the next story interaction'
                }
                Start-Sleep -Milliseconds 100
                $storyTrace = [string] (Get-RuntimeTraceText)
                $beforeBegin = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'hover-wait phase=begin'
                $beforeComplete = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'hover-wait phase=complete'
                $afterDialogQueries = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'dialog-action-query rows='
                if ($afterDialogQueries -gt
                        $script:consumedDialogQueryCount) {
                    $candidate = Get-LatestDialogActionQuery `
                        -TraceText $storyTrace
                    if ($null -ne $candidate -and $candidate.Rows -ge 1) {
                        if (Test-CampaignTransitionPending `
                                -TraceText $storyTrace) {
                            $preClickTransitionQuery = $candidate
                        } else {
                            $preClickChoice = $candidate
                        }
                        break
                    }
                }
            } while ((Get-Date) -lt $preClickDeadline)
            if ($null -ne $preClickTransitionQuery) {
                Write-Output (('campaign transition query before click: ' +
                    'panel_x={0} row0={1}') -f
                    $preClickTransitionQuery.PanelX,
                    $preClickTransitionQuery.Row0)
                Invoke-DialogFirstChoice -Query $preClickTransitionQuery
                $script:consumedDialogQueryCount =
                    Get-CumulativeTraceMatchCount `
                        -TraceText (Get-RuntimeTraceText) `
                        -Pattern 'dialog-action-query rows='
                continue
            }
            if ($null -ne $preClickChoice) {
                Invoke-DialogFirstChoice -Query $preClickChoice
                ++$storyChoiceCount
                Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                --$storyClick
                continue
            }
            if ($beforeBegin -le $beforeComplete) {
                Write-Output (('story interaction boundary: no pending ' +
                    'hover-wait after click={0}') -f ($storyClick - 1))
                $storyTerminalReached = $true
                break
            }
            Invoke-StoryMouseClick
            $lastClickedWaitBegin = $beforeBegin
            $lastClickAt = Get-Date

            $clickTimeoutSeconds = if ($env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS) {
                [int] $env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS
            } else {
                90
            }
            $clickDeadline = (Get-Date).AddSeconds($clickTimeoutSeconds)
            $nextClickRetry = (Get-Date).AddSeconds(1)
            $progressBegin = $beforeBegin
            $progressComplete = $beforeComplete
            $progressDialogQueries = $beforeDialogQueries
            $progressSequenceEvents = Get-CumulativeTraceMatchCount `
                -TraceText $storyTrace `
                -Pattern '(?m)^sequence-(?:command|result) '
            $progressTransitionActionEnds = Get-CumulativeTraceMatchCount `
                -TraceText $storyTrace `
                -Pattern '(?m)^action-restore end action='
            $readyForClick = $false
            $storyBoundary = $false
            $transitionBoundary = $false
            $nextNativeDialogCheck = Get-Date
            $storyClickRetryCount = 0
            $nextStoryProgressCheck = (Get-Date).AddSeconds(
                $StoryStallSeconds)
            do {
                if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                    throw ('game exited during story click ' + $storyClick +
                        ' exitCode=' + (Get-GameExitCode))
                }
                Start-Sleep -Milliseconds 100
                $storyTrace = [string] (Get-RuntimeTraceText)
                $afterBegin = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'hover-wait phase=begin'
                $afterComplete = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'hover-wait phase=complete'
                $completedAdvanced = $afterComplete -gt $beforeComplete
                $nextStarted = $afterBegin -gt $beforeBegin
                $afterDialogQueries = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'dialog-action-query rows='
                $afterSequenceEvents = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace `
                    -Pattern '(?m)^sequence-(?:command|result) '
                $lastTransitionCommandAt = ([string] $storyTrace).LastIndexOf(
                    'sequence-command code=10 ',
                    [StringComparison]::Ordinal)
                $lastTransitionResultAt = ([string] $storyTrace).LastIndexOf(
                    'sequence-result code=10 result=',
                    [StringComparison]::Ordinal)
                $transitionInProgress =
                    $lastTransitionCommandAt -gt $lastTransitionResultAt
                $lastActionRestoreWaitEnd = ([string] $storyTrace).LastIndexOf(
                    'action-restore wait-end action=',
                    [StringComparison]::Ordinal)
                $lastActionRestoreEnd = ([string] $storyTrace).LastIndexOf(
                    'action-restore end action=',
                    [StringComparison]::Ordinal)
                $lastHoverBegin = ([string] $storyTrace).LastIndexOf(
                    'hover-wait phase=begin',
                    [StringComparison]::Ordinal)
                $lastHoverComplete = ([string] $storyTrace).LastIndexOf(
                    'hover-wait phase=complete',
                    [StringComparison]::Ordinal)
                $transitionAwaitingClick = $transitionInProgress -and
                    $lastActionRestoreWaitEnd -gt $lastActionRestoreEnd -and
                    $lastHoverBegin -gt $lastHoverComplete
                $afterTransitionActionEnds = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace `
                    -Pattern '(?m)^action-restore end action='
                if ($transitionInProgress -and
                        $afterTransitionActionEnds -gt
                            $progressTransitionActionEnds) {
                    # Campaign-transition pages contain interactive native
                    # action-restore demonstrations. Each completed action is
                    # real forward progress and resets the consecutive retry
                    # guard without treating ordinary hover heartbeats as
                    # progress.
                    $nextStoryProgressCheck = (Get-Date).AddSeconds(
                        $StoryStallSeconds)
                    $progressTransitionActionEnds =
                        $afterTransitionActionEnds
                    $storyClickRetryCount = 0
                }
                if ($afterSequenceEvents -gt $progressSequenceEvents) {
                    # Only native script commands prove that this story click
                    # advanced. Hover waits also occur during combat previews
                    # and action-restore demonstrations, so treating them as
                    # progress would retry the same story click forever.
                    $nextStoryProgressCheck = (Get-Date).AddSeconds(
                        $StoryStallSeconds)
                    $progressSequenceEvents = $afterSequenceEvents
                }
                if ($afterBegin -gt $progressBegin -or
                        $afterComplete -gt $progressComplete -or
                        $afterDialogQueries -gt $progressDialogQueries) {
                    # A single player action can legitimately traverse a
                    # multi-page campaign transition with several native waits.
                    # Keep the click alive while native progress is observable.
                    $clickDeadline = (Get-Date).AddSeconds($clickTimeoutSeconds)
                    $progressBegin = $afterBegin
                    $progressComplete = $afterComplete
                    $progressDialogQueries = $afterDialogQueries
                }
                if (-not $readyForClick -and -not $storyBoundary -and
                        -not $transitionBoundary -and
                        (Get-Date) -ge $nextStoryProgressCheck) {
                    throw (('story click {0} made no native script progress ' +
                        'for {1} seconds after {2} retries ' +
                        '(begin={3} complete={4} dialog_queries={5} ' +
                        'sequence_events={6})') -f $storyClick,
                        $StoryStallSeconds, $storyClickRetryCount,
                        $afterBegin, $afterComplete, $afterDialogQueries,
                        $afterSequenceEvents)
                }
                # Blocking campaign transitions can publish their next
                # interaction wait before a choice is rendered. Inspect new
                # choice queries even when a wait has already started.
                if ($afterDialogQueries -gt
                        $script:consumedDialogQueryCount) {
                    $choiceTransitionCommandAt = ([string] $storyTrace).LastIndexOf(
                        'sequence-command code=10 ',
                        [StringComparison]::Ordinal)
                    $choiceTransitionResultAt = ([string] $storyTrace).LastIndexOf(
                        'sequence-result code=10 result=',
                        [StringComparison]::Ordinal)
                    if ($choiceTransitionCommandAt -gt $choiceTransitionResultAt) {
                        # Campaign-transition dialogue uses the same native
                        # dialog-query trace as a real story choice. Its query
                        # is a text page, not a selectable menu. Keep advancing
                        # those pages with ordinary story clicks until the
                        # transition handler returns its sequence result.
                        if ((Get-GameWindows) -match
                                'id=1287 class=Button .* visible=True') {
                            Write-Output (('transition action menu preceded choice: ' +
                                'closing with native cancel at click={0}') -f $storyClick)
                            $cancelLines = @(& $controlInvoker `
                                -ProcessId $gameProcessId `
                                -DesktopName $desktopName `
                                -ControlId 2 `
                                -WindowMatchControlId 1287 `
                                -Post `
                                -Activate)
                            if (-not ($cancelLines | Where-Object { $_ -eq 'sent' })) {
                                throw ('transition action menu cancel failed: ' +
                                    ($cancelLines -join '; '))
                            }
                            $script:consumedDialogQueryCount = $afterDialogQueries
                            $progressDialogQueries = $afterDialogQueries
                            $clickDeadline = (Get-Date).AddSeconds(
                                $clickTimeoutSeconds)
                            $lastClickAt = Get-Date
                            $nextNativeDialogCheck = (Get-Date).AddSeconds(1)
                            continue
                        }
                        $transitionQuery = Get-LatestDialogActionQuery `
                            -TraceText $storyTrace
                        if ($null -ne $transitionQuery -and
                                $transitionQuery.Rows -ge 1 -and
                                $transitionQuery.PanelX -ge 0) {
                            # The fixed transition pages use the dialog action
                            # query ABI for deterministic text/response pages.
                            # They still require the first native row, but are
                            # not player story-choice decisions.
                            Write-Output (('campaign transition query advanced: ' +
                                'panel_x={0} row0={1}') -f
                                $transitionQuery.PanelX,
                                $transitionQuery.Row0)
                            Invoke-DialogFirstChoice `
                                -Query $transitionQuery
                            $afterTransitionQueries =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText (Get-RuntimeTraceText) `
                                    -Pattern 'dialog-action-query rows='
                            $script:consumedDialogQueryCount =
                                $afterTransitionQueries
                            $progressDialogQueries =
                                $afterTransitionQueries
                            $clickDeadline = (Get-Date).AddSeconds(
                                $clickTimeoutSeconds)
                            continue
                        }
                    } else {
                        $choiceQuery = Get-LatestDialogActionQuery `
                            -TraceText $storyTrace
                        if ($null -ne $choiceQuery -and
                                $choiceQuery.Rows -ge 1) {
                            Write-Output (('story choice appeared during click {0}: ' +
                                'panel_x={1} row0={2}') -f $storyClick,
                                $choiceQuery.PanelX, $choiceQuery.Row0)
                            Invoke-DialogFirstChoice -Query $choiceQuery
                            $beforeDialogQueries =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText $script:storyTrace `
                                    -Pattern 'dialog-action-query rows='
                            $progressDialogQueries = $beforeDialogQueries
                            $clickDeadline = (Get-Date).AddSeconds(
                                $clickTimeoutSeconds)
                            ++$storyChoiceCount
                            Write-Output ('story choice count: {0}' -f
                                $storyChoiceCount)
                            continue
                        }
                    }
                }
                $lastComplete = ([string] $storyTrace).LastIndexOf(
                    'hover-wait phase=complete',
                    [StringComparison]::Ordinal)
                $storyTail = if ($lastComplete -ge 0) {
                    ([string] $storyTrace).Substring(
                        [int] $lastComplete)
                } else {
                    ''
                }
                $lastSequenceMarker = 'sequence-command code='
                $lastSequenceAt = ([string] $storyTrace).LastIndexOf(
                    $lastSequenceMarker, [StringComparison]::Ordinal)
                $lastSequenceCode = if ($lastSequenceAt -ge 0) {
                    $codeAt = $lastSequenceAt + $lastSequenceMarker.Length
                    ([string] $storyTrace).Substring(
                        [int] $codeAt, 2)
                } else {
                    ''
                }
                $storyBoundary = $completedAdvanced -and -not $nextStarted -and
                    $storyTail -match (
                        '(?s)sequence-command code=23 .*' +
                        'sequence-command code=24 .*' +
                        'sequence-command code=12 ')
                # A new interaction wait is sufficient evidence that the
                # previous click advanced the sequence. Some native scene
                # transitions start the next wait without emitting a trace
                # line for the previous completion count.
                # Command 0x10's campaign transition can expose the next
                # hover-wait before the transition handler has returned.
                # Clicking that early enters the subsequent script action while
                # the transition is still unwinding, which can open unrelated
                # native windows and make a valid story state appear stuck.
                $readyForClick = $nextStarted -and -not $transitionInProgress
                # Command 0x10 renders the blocking campaign transition flow.
                # Its command trace is emitted before the transition starts, so
                # absence of a new click wait is not evidence that the story
                # has ended. Wait for the native handler to publish its return
                # result instead of treating a quiet UI as a completed state.
                $transitionBoundary = $completedAdvanced -and -not $nextStarted -and
                    $lastSequenceCode -eq '10' -and
                    $storyTrace -match 'sequence-result code=10 result='
                if (-not $readyForClick -and -not $storyBoundary -and
                        -not $transitionBoundary -and
                        (Get-Date) -ge $nextNativeDialogCheck) {
                    # An action menu can remain visible behind a still-active
                    # campaign-choice modal. Resolve a newly published choice
                    # before treating any visible action control as terminal.
                    $script:storyTrace = [string] (Get-RuntimeTraceText)
                    $modalQueryCount = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern 'dialog-action-query rows='
                    $modalChoice = Get-LatestDialogActionQuery `
                        -TraceText $script:storyTrace
                    if (-not $transitionInProgress -and
                            $modalQueryCount -gt
                            $script:consumedDialogQueryCount -and
                            $null -ne $modalChoice -and
                            $modalChoice.Rows -ge 1) {
                        Write-Output (('story choice appeared before native ' +
                            'action terminal: panel_x={0} row0={1}') -f
                            $modalChoice.PanelX, $modalChoice.Row0)
                        Invoke-DialogFirstChoice -Query $modalChoice
                        ++$storyChoiceCount
                        Write-Output ('story choice count: {0}' -f
                            $storyChoiceCount)
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        continue
                    }
                    $nativeWindows = Get-GameWindows
                    $lastCampaignBeginAt = ([string] $storyTrace).
                        LastIndexOf('campaign-transition stage=begin',
                            [StringComparison]::Ordinal)
                    $lastCampaignCompleteAt = ([string] $storyTrace).
                        LastIndexOf('campaign-transition stage=complete',
                            [StringComparison]::Ordinal)
                    $lastBattleReadyAt = ([string] $storyTrace).
                        LastIndexOf('battle-active-round ready',
                            [StringComparison]::Ordinal)
                    $battleReadyAfterTransition = $lastCampaignBeginAt -ge 0 -and
                        $lastCampaignCompleteAt -gt $lastCampaignBeginAt -and
                        $lastBattleReadyAt -gt $lastCampaignCompleteAt
                    if ($battleReadyAfterTransition) {
                        # The first player-controlled action menu is the real
                        # terminal boundary of the opening story. Its native
                        # Cancel button also has control id 2, so it must be
                        # recognised before the unexpected-confirmation probe
                        # below mistakes the battle menu for a stray dialog.
                        $storyTerminalReached = $true
                        Write-Output (('story terminated at native unit action ' +
                            'menu: click={0}') -f $storyClick)
                        break
                    }
                    $unexpectedConfirmHandle = if (
                            [string]::IsNullOrWhiteSpace($nativeWindows)) {
                        # Desktop window enumeration can briefly return no
                        # snapshot while a native transition recreates its
                        # top-level windows. It is not evidence that a dialog
                        # exists; retry on the next bounded audit tick.
                        0
                    } else {
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $nativeWindows -ControlId 2
                    }
                    if ($unexpectedConfirmHandle -ne 0) {
                        # Campaign-transition artwork can overlap a map unit.
                        # A stray story click then opens the original unit
                        # information dialog, which owns input. Clicking the
                        # map repeatedly cannot advance it; close its native
                        # confirmation control and resume the actual script.
                        $dismissLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -WindowHandle $unexpectedConfirmHandle `
                            -ControlId 2 `
                            -Message 0x00F5 `
                            -Post `
                            -Activate)
                        if (-not ($dismissLines | Where-Object { $_ -eq 'sent' })) {
                            throw ('story unexpected dialog dismissal failed: ' +
                                ($dismissLines -join '; '))
                        }
                        Write-Output (('story dismissed unexpected native ' +
                            'confirmation at click={0}') -f $storyClick)
                        ++$storyUnexpectedDialogDismissals
                        $nextNativeDialogCheck = (Get-Date).AddSeconds(1)
                        $nextClickRetry = Get-Date
                        $lastClickedWaitBegin = -1
                        continue
                    }
                    if ($transitionInProgress -and $nativeWindows -match
                            'id=1287 class=Button .* visible=True') {
                        # The third transition page reaches an original resource
                        # 0x117 action-menu demonstration. It is modal by design;
                        # closing it through the native Cancel button resumes the
                        # same handler. Sending story clicks to the game window
                        # cannot reach this child dialog and only appears hung.
                        Write-Output (('transition action menu appeared: ' +
                            'closing with native cancel at click={0}') -f
                            $storyClick)
                        $cancelLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1287 `
                            -Post `
                            -Activate)
                        if (-not ($cancelLines | Where-Object { "$_" -eq 'sent' })) {
                            throw ('transition action menu cancel failed: ' +
                                ($cancelLines -join '; '))
                        }
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        $lastClickAt = Get-Date
                        $nextNativeDialogCheck = (Get-Date).AddSeconds(1)
                        continue
                    }
                    if ($lastTransitionResultAt -gt $lastTransitionCommandAt -and
                            $nativeWindows -match
                            'id=1287 class=Button .* visible=True') {
                        $storyTerminalReached = $true
                        Write-Output (('story terminated at native unit action menu: ' +
                            'click={0}') -f $storyClick)
                        break
                    }
                    $nextNativeDialogCheck = (Get-Date).AddSeconds(2)
                }
                if (-not $readyForClick -and -not $storyBoundary -and
                        -not $transitionBoundary -and
                        ((-not $transitionInProgress) -or
                            $transitionAwaitingClick) -and
                        $afterBegin -gt $afterComplete -and
                        (Get-Date) -ge $nextClickRetry -and
                        ($afterBegin -gt $lastClickedWaitBegin -or
                            ((Get-Date) - $lastClickAt).TotalSeconds -ge 0.5)) {
                    if ($storyClickRetryCount -ge $StoryClickRetryLimit) {
                        throw (('story click {0} repeated {1} times without ' +
                            'advancing the native script ' +
                            '(begin={2} complete={3} dialog_queries={4} ' +
                            'sequence_events={5})') -f $storyClick,
                            $storyClickRetryCount, $afterBegin,
                            $afterComplete, $afterDialogQueries,
                            $afterSequenceEvents)
                    }
                    Write-Output ('story click retry: click={0}' -f $storyClick)
                    if ($storyUnexpectedDialogDismissals -gt 0) {
                        # Campaign artwork can leave a map unit under the
                        # normal dialogue point. Retry at a map-free corner
                        # after dismissing the native unit-information modal.
                        Invoke-StoryMouseClick -X 0x20 -Y 0x20
                    } else {
                        Invoke-StoryMouseClick
                    }
                    ++$storyClickRetryCount
                    $lastClickedWaitBegin = $afterBegin
                    $lastClickAt = Get-Date
                    $nextClickRetry = (Get-Date).AddMilliseconds(100)
                }
            } while (-not $readyForClick -and -not $storyBoundary -and
                -not $transitionBoundary -and
                (Get-Date) -lt $clickDeadline)
            if ($transitionBoundary) {
                Write-Output (('story boundary reached by completed campaign transition: ' +
                    'clicks={0} complete={1}') -f $storyClick, $afterComplete)
                $storyTerminalReached = $true
                break
            }
            if ($storyTerminalReached) {
                break
            }
            if ($storyBoundary) {
                Write-Output ('story boundary reached: clicks={0} complete={1}' -f
                    $storyClick, $afterComplete)
                if (-not $ExerciseStoryChoice) {
                    Get-GameWindows
                }
                # Command 0x12 ends the dialogue page by opening a choice.
                # The command trace can become visible before the choice has
                # finished drawing, so do not treat that intermediate state as
                # the battle boundary. Resolve the first choice for every story
                # gate; ExerciseStoryChoice only tightens the failure check.
                $choiceReadyDeadline = (Get-Date).AddSeconds(10)
                $choiceQuery = $null
                $choiceQueryCount = 0
                do {
                    $script:storyTrace = Get-RuntimeTraceText
                    $choiceQuery = Get-LatestDialogActionQuery `
                        -TraceText $script:storyTrace
                    $choiceQueryCount = Get-CumulativeTraceMatchCount `
                        -TraceText $script:storyTrace `
                        -Pattern 'dialog-action-query rows='
                    $choiceTransitionPending = Test-CampaignTransitionPending `
                        -TraceText $script:storyTrace
                    if ($choiceQueryCount -gt
                            $script:consumedDialogQueryCount -and
                        -not $choiceTransitionPending -and
                        $null -ne $choiceQuery -and
                        $choiceQuery.Rows -ge 1) {
                        break
                    }
                    Start-Sleep -Milliseconds 50
                } while ((Get-Date) -lt $choiceReadyDeadline)
                if ($choiceQueryCount -gt
                        $script:consumedDialogQueryCount -and
                    -not $choiceTransitionPending -and
                    $null -ne $choiceQuery -and
                    $choiceQuery.Rows -ge 1) {
                    Start-Sleep -Milliseconds 100
                    Invoke-DialogFirstChoice -Query $choiceQuery
                    ++$storyChoiceCount
                    Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                    continue
                }
                if ($choiceQueryCount -gt
                        $script:consumedDialogQueryCount -and
                    $choiceTransitionPending -and
                    $null -ne $choiceQuery -and
                    $choiceQuery.Rows -ge 1) {
                    Write-Output (('campaign transition choice-page advanced: ' +
                        'panel_x={0} row0={1}') -f
                        $choiceQuery.PanelX, $choiceQuery.Row0)
                    Invoke-DialogFirstChoice -Query $choiceQuery
                    $script:consumedDialogQueryCount =
                        Get-CumulativeTraceMatchCount `
                            -TraceText (Get-RuntimeTraceText) `
                            -Pattern 'dialog-action-query rows='
                    continue
                }
                if ($ExerciseStoryChoice) {
                    throw 'first story choice did not finish drawing'
                }
                $storyTerminalReached = $true
                break
            }
            if (-not $readyForClick) {
                $choiceQuery = Get-LatestDialogActionQuery `
                    -TraceText $storyTrace
                $afterDialogQueries = Get-CumulativeTraceMatchCount `
                    -TraceText $storyTrace -Pattern 'dialog-action-query rows='
                if ($afterDialogQueries -gt
                        $script:consumedDialogQueryCount -and
                    $null -ne $choiceQuery -and $choiceQuery.Rows -ge 1) {
                    if (Test-CampaignTransitionPending `
                            -TraceText $storyTrace) {
                        Write-Output (('campaign transition query after click ' +
                            '{0}: panel_x={1} row0={2}') -f $storyClick,
                            $choiceQuery.PanelX, $choiceQuery.Row0)
                        Invoke-DialogFirstChoice -Query $choiceQuery
                        $script:consumedDialogQueryCount =
                            Get-CumulativeTraceMatchCount `
                                -TraceText (Get-RuntimeTraceText) `
                                -Pattern 'dialog-action-query rows='
                    } else {
                        Write-Output (('story choice appeared after click ' +
                            '{0}: panel_x={1} row0={2}') -f $storyClick,
                            $choiceQuery.PanelX, $choiceQuery.Row0)
                        Invoke-DialogFirstChoice -Query $choiceQuery
                        ++$storyChoiceCount
                    }
                    continue
                }
                if ($env:CAOCAO_GATE_FAILURE_PAUSE_SECONDS) {
                    $failurePauseSeconds =
                        [int] $env:CAOCAO_GATE_FAILURE_PAUSE_SECONDS
                    Write-Output (('story failure pause: click={0} pid={1} ' +
                        'desktop={2} seconds={3}') -f $storyClick,
                        $gameProcessId, $desktopName, $failurePauseSeconds)
                    Start-Sleep -Seconds $failurePauseSeconds
                }
                throw ('story did not advance after click ' + $storyClick)
            }
            Write-Output ('story interaction advanced: click={0} begin={1} complete={2}' -f
                $storyClick, $afterBegin, $afterComplete)
        }

        if (-not $storyTerminalReached) {
            throw ('story did not reach a terminal boundary within ' +
                $StoryClicks + ' interactions')
        }
        if ($storyTrace -notmatch 'sequence-command code=14 ') {
            throw 'story trace does not contain the native action-text command'
        }
        if ($storyTrace -match 'native-exception ') {
            throw 'story trace contains a native exception'
        }

        if ($env:CAOCAO_GATE_VERIFY_POST_STORY) {
            $postStoryWindows = ''
            $postStoryWindowDeadline = (Get-Date).AddSeconds(30)
            $postStoryStableSamples = 0
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited before the post-story window stabilized'
                }
                $postStoryWindows = Get-GameWindows
                # Match the native dialog handle and its stable control id
                # instead of its localized title so this Windows PowerShell 5
                # script stays encoding independent.
                $detailHandle = Get-VisibleNativeDialogHandleForControl `
                    -Windows $postStoryWindows -ControlId 1027
                if ($detailHandle -ne 0) {
                    # The transition's final unit roster is interactive. A
                    # story click can legitimately select a unit and open its
                    # native detail page. Confirm it through the actual button
                    # before requiring the first battle action menu.
                    Write-Output 'post-story unit detail appeared: confirming'
                    $confirmLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 2 `
                        -WindowMatchControlId 1027 `
                        -WindowHandle $detailHandle `
                        -Message 0x00F5 `
                        -Activate)
                    if (-not ($confirmLines | Where-Object { "$_" -eq 'sent' })) {
                        throw ('post-story unit detail confirmation failed: ' +
                            ($confirmLines -join '; '))
                    }
                    $postStoryStableSamples = 0
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $nativeActionMenuVisible = $postStoryWindows -match
                    'id=1287 class=Button .* visible=True'
                $nativeModalVisible = $postStoryWindows -match
                    'window=\d+ class=#32770 .* visible=True'
                if ($nativeActionMenuVisible -or -not $nativeModalVisible) {
                    if ($postStoryWindows -match
                        'id=113 class=ToolbarWindow32 .* visible=True') {
                        ++$postStoryStableSamples
                        if ($postStoryStableSamples -ge 8) { break }
                    } else {
                        $postStoryStableSamples = 0
                    }
                } else {
                    $postStoryStableSamples = 0
                }
                Start-Sleep -Milliseconds 250
            } while ((Get-Date) -lt $postStoryWindowDeadline)
            if ($postStoryStableSamples -lt 8) {
                $visibleModalSummary = [string]::Join('; ', @(
                    [regex]::Matches(
                        $postStoryWindows,
                        'window=\d+ class=(?<class>[^ ]+) title=(?<title>[^\r\n]*) visible=True') |
                        ForEach-Object {
                            '{0}:{1}' -f $_.Groups['class'].Value,
                            $_.Groups['title'].Value
                        }))
                throw (('main game window did not remain stable after the ' +
                    'story boundary; visible top-level windows: {0}') -f
                    $visibleModalSummary)
            }
            $visibleClasses = [regex]::Matches(
                $postStoryWindows,
                'window=\d+ class=(?<class>[^ ]+) title=[^\r\n]* visible=True') |
                ForEach-Object { $_.Groups['class'].Value } |
                Where-Object { $_ -in @(
                    'ToolbarWindow32', 'HexMapName', 'HexTurnName') } |
                Sort-Object -Unique
            Write-Output ('post-story visible native classes: {0}' -f
                ($visibleClasses -join ', '))
        }
    }

        if ($CaptureBattleCheckpointOnly -and
                -not $battleCheckpointCaptureOnlyCompleted) {
            # The campaign transition exposes its final battle frame before
            # the transient native dialog has finished closing. Sample the
            # trace and actual window tree together for several stable frames
            # so a closing popup cannot turn an otherwise valid checkpoint
            # into a one-shot false negative.
            $captureDeadline = (Get-Date).AddSeconds(30)
            $captureStableSamples = 0
            $captureTraceReady = $false
            $captureWindows = ''
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited before the battle checkpoint stabilized'
                }
                $captureTrace = [string] (Get-RuntimeTraceText)
                $captureWindows = Get-GameWindows
                $captureDetailHandle =
                    Get-VisibleNativeDialogHandleForControl `
                        -Windows $captureWindows -ControlId 1027
                if ($captureDetailHandle -ne 0) {
                    Write-Output 'battle checkpoint: closing transition unit detail'
                    $captureCloseLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 2 `
                        -WindowMatchControlId 1027 `
                        -WindowHandle $captureDetailHandle `
                        -Message 0x00F5 `
                        -Activate)
                    if (-not ($captureCloseLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('battle checkpoint unit detail dismissal failed: ' +
                            ($captureCloseLines -join '; '))
                    }
                    $captureStableSamples = 0
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $captureTraceReady = $captureTrace -match
                    '(?m)^battle-(?:initial|active)-candidate unit=' -or
                    $captureWindows -match
                    'id=1287 class=Button .* visible=True'
                $captureSurfaceStable = $captureTraceReady -and
                    $captureWindows -match
                    'id=113 class=ToolbarWindow32 .* visible=True' -and
                    $captureWindows -notmatch
                    'window=\d+ class=#32770 .* visible=True'
                if ($captureSurfaceStable) {
                    ++$captureStableSamples
                    if ($captureStableSamples -ge 4) { break }
                } else {
                    $captureStableSamples = 0
                }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $captureDeadline)
            if ($captureStableSamples -lt 4) {
                $captureVisibleWindows = [string]::Join('; ', @(
                    [regex]::Matches(
                        $captureWindows,
                        'window=\d+ class=(?<class>[^ ]+) title=(?<title>[^\r\n]*) visible=True') |
                        ForEach-Object {
                            '{0}:{1}' -f $_.Groups['class'].Value,
                            $_.Groups['title'].Value
                        }))
                throw (('capture-only checkpoint did not reach a stable ' +
                    'battle surface; trace_ready={0}; visible={1}') -f
                    $captureTraceReady, $captureVisibleWindows)
            }
            $battleCheckpointEvidence =
                Save-PlaythroughBattleCheckpoint -SlotIndex 0
            $battleCheckpointCaptureOnlyCompleted = $true
            Write-Output (('runtime checkpoint: battle checkpoint captured ' +
                'after the story at {0}') -f
                $battleCheckpointEvidence.nativeDirectory)
        }

        if ($CaptureBattleCheckpoint -and $LoadedCheckpointOnly) {
            $battleCheckpointEvidence =
                Save-PlaythroughBattleCheckpoint -SlotIndex 0
            if ($null -ne $loadedCheckpointEvidence) {
                $loadedCheckpointEvidence.battleCheckpoint =
                    $battleCheckpointEvidence
            }
            Write-Output (('runtime checkpoint: loaded state saved to ' +
                'isolated slot 1 at {0}') -f
                $battleCheckpointEvidence.nativeDirectory)
        }

        if (($ExercisePlaythrough -or $ExerciseLoadedBattle) -and
                -not $LoadedCheckpointOnly -and
                -not $CaptureBattleCheckpointOnly) {
            Write-Output ('runtime checkpoint: entering full battle playthrough ' +
                'mode={0}' -f $(if ($ExerciseLoadedBattle) {
                    'loaded-save'
                } else {
                    'new-game'
                }))
            $playthroughStarted = Get-Date
            $playthroughDeadline = $playthroughStarted.AddSeconds(
                $PlaythroughTimeoutSeconds)
            $playthroughAttacks = @()
            $playthroughAttackAttempts = 0
            $playthroughNativeMisses = 0
            $script:playthroughDefeatedEnemies = New-Object `
                'System.Collections.Generic.HashSet[int]'
            $playthroughRounds = 0
            $playthroughActions = 0
            $playthroughTerminalState = $null
            $playthroughTerminalEvidence = $null
            $script:playthroughNativeTerminalHandoff = $null
            $playthroughPostEncounterCompleted = $false
            $playthroughNoAliveEnemySince = $null
            $lastPlaythroughTraceLength = -1
            $playthroughTraceProgressAt = Get-Date
            $playthroughStallSignature = ''
            $playthroughStallSince = Get-Date
            $playthroughLoopStage = 'entered'
            $candidateWithoutRenderedPositionSince = $null
            $candidateFilteredEmptySince = $null
            $candidateHoverCount = 0
            $playthroughCheckpointEvidence = $null
            $capturePlaythroughCheckpointPending = $false
            $captureEnemyRoundEndedForActive = -1
            $captureEnemyRoundsEnded = 0
            $unit = 0
            $enemyUnits = @(35..48)
            $loadedSaveBattleRoster = @()
            $loadedSaveEnemyCells = @()
            $playthroughViewportScrollFailures = 0
            $playthroughViewportDiagnostic = ''
            $adjacentObjectiveEnabled =
                $AdjacentObjectiveActorUnit -ge 0 -and
                    $AdjacentObjectiveTargetUnit -ge 0
            $adjacentObjectiveReached = $false
            $playthroughPositionalActorActedRound = -1
            $objectiveUnitsExplicit = $ObjectiveUnits.Count -gt 0 -or
                $adjacentObjectiveEnabled
            $extraObjectiveUnits = if ($adjacentObjectiveEnabled) {
                @($AdjacentObjectiveTargetUnit)
            } else {
                @()
            }
            $objectiveUnitSlots = @(@($ObjectiveUnits) +
                @($extraObjectiveUnits) |
                ForEach-Object { [int] $_ } | Select-Object -Unique)
            $objectiveLastRenderedPositions = @{}
            $playthroughUnitMoved = $false
            $script:playthroughRealDisplacement = $false
            $victoryTarget = ''
            $playthroughPendingActionTargets = @()
            $script:playthroughFocusTargetUnit = -1
            $script:playthroughEnemyStatusBaseline = @{}
            $script:playthroughNavigationVisitedCells = @{}
            $script:playthroughActionMenuPending = $false
            $playthroughDetailConfirmations = 0
            $script:playthroughRejectedDestinations = @{}
            $script:playthroughRejectedDestinationRound = -1
            $script:playthroughRejectedDestinationUnit = -1
            $script:playthroughLastMapCellByUnit = @{}
            # Visit counts are a finite tie-level steering penalty. Treating
            # every unseen cell as strictly better than the objective route
            # made the driver explore the whole northern map instead of
            # advancing south toward the fixed objective.
            $script:playthroughPositionalVisitedCells =
                New-Object 'System.Collections.Generic.Dictionary[string,int]'
            $script:playthroughUnavailableSelfCells = @{}
            $script:playthroughWalkableCells = @{}
            $script:playthroughWalkableTraceLength = 0
            $campaignBattleIndex = 0
            $campaignSortieSent = $false
            $campaignEcConfirmed = $false
            $lastDetailOpenCount = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) -Pattern 'UD-(?:OPEN|FULL)'
            $lastActiveRoundCount = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) `
                -Pattern 'battle-active-round enter'
            # State two is the native post-encounter processing path. It is
            # terminal only after the exact phase-return, process-begin and
            # return sequence; objective proof is checked separately below. A
            # round-limit
            # state three remains a terminal failure that must be reported.
            $terminalPattern = Get-NativeBattleTerminalPattern
            $postEncounterPattern = Get-NativeBattlePostEncounterPattern
            $playthroughTerminalBaseline = Get-CumulativeTraceMatchCount `
                -TraceText (Get-RuntimeTraceText) `
                -Pattern $terminalPattern `
                -Key 'battle-terminal'
            $playthroughPostEncounterBaseline =
                Get-CumulativeTraceMatchCount `
                    -TraceText (Get-RuntimeTraceText) `
                    -Pattern $postEncounterPattern `
                    -Key 'battle-post-encounter'

            # A loaded save may resume an automatic story sequence before the
            # first player-controlled round. Rendered units alone are not proof
            # that map input is live; require an active-round or action-menu
            # checkpoint before attempting movement.
            $readyTimeout = if ($ExerciseLoadedBattle) {
                $LoadedBattleReadyTimeoutSeconds
            } else {
                90
            }
            $playthroughReadyDeadline = (Get-Date).AddSeconds($readyTimeout)
            $playthroughReady = $false
            $readyDialogueWaitCount = 0
            $readyWindows = ''
            $nextReadyWindowAudit = Get-Date
            $script:loadedCampSortieSent = $false
            $script:sortieDialogConfirmed = $false
            $script:campFixedConfirmations = 0
            $script:campSaveDialogs = 0
            # A loaded save can resume on the pre-battle camp map even when
            # its original checkpoint was not one of the known camp slots.
            # R_01's post-scenario autosave is one example: after its opening
            # story it polls consume_global until the native sortie command
            # runs. The four 50x50 status windows below still gate every camp
            # action, so enabling this path for any loaded battle cannot click
            # an ordinary battlefield script.
            $loadedCampCheckpoint = $ExerciseLoadedBattle
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited while waiting for the battle input phase'
                }
                # This loop runs while scripted combat is still active. Trace
                # files can contain millions of idle command lines, and window
                # enumeration starts a helper process. Read only the diagnostic
                # tail and audit native windows at a bounded cadence; neither
                # optimization changes the condition used to accept input.
                $readyTrace = Get-RuntimeTraceTailText
                $readyTerminalCount = Get-CumulativeTraceMatchCount `
                    -TraceText (Get-RuntimeTraceText) `
                    -Pattern $terminalPattern -Key 'battle-terminal'
                $readyPostEncounterCount = Get-CumulativeTraceMatchCount `
                    -TraceText (Get-RuntimeTraceText) `
                    -Pattern $postEncounterPattern `
                    -Key 'battle-post-encounter'
                if ($readyTerminalCount -gt $playthroughTerminalBaseline -or
                        ($LoadedBattleVictoryBoundaryOnly -and
                            $readyPostEncounterCount -gt
                                $playthroughPostEncounterBaseline)) {
                    # A loaded checkpoint can reach its terminal while a
                    # scripted action is still finishing. Let the main loop
                    # record the terminal instead of waiting for input that
                    # will never become available.
                    $playthroughReady = $true
                    break
                }
                if ((Get-Date) -ge $nextReadyWindowAudit) {
                    $readyWindows = Get-GameWindows
                    $nextReadyWindowAudit = (Get-Date).AddMilliseconds(750)
                }
                if ($loadedCampCheckpoint -and
                        -not $script:loadedCampSortieSent -and
                        $readyTrace -match 'sequence-command code=07 ') {
                    # Slot 10 is saved in the pre-battle camp. Its scripted
                    # sequence polls consume_global() until the native sortie
                    # command runs. Four visible child dialogs are the status
                    # buttons. place_status_window positions selector N at
                    # x - 50 * (N + 1), so screen order left-to-right is
                    # slots 3, 2, 1, 0. The leftmost visible child is slot 3,
                    # whose native command is sortie.
                    $campStatusWindows = @([regex]::Matches(
                        $readyWindows,
                        '(?m)^\s+child=(?<handle>\d+) id=0 class=#32770 ' +
                            'title= visible=True rect=(?<left>\d+),(?<top>\d+),' +
                            '(?<right>\d+),(?<bottom>\d+) ') | ForEach-Object {
                        $left = [int] $_.Groups['left'].Value
                        $top = [int] $_.Groups['top'].Value
                        $right = [int] $_.Groups['right'].Value
                        $bottom = [int] $_.Groups['bottom'].Value
                        if (($right - $left) -eq 50 -and
                                ($bottom - $top) -eq 50) {
                            [pscustomobject] @{
                                Handle = [UInt64] $_.Groups['handle'].Value
                                Left = $left
                                Top = $top
                            }
                        }
                    } | Sort-Object Left)
                    if ($campStatusWindows.Count -ge 4) {
                        $sortieHandle = [UInt64] $campStatusWindows[0].Handle
                        $sortieLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -WindowHandle $sortieHandle `
                            -ControlId 0 `
                            -Message 0x0111 `
                            -WParam 0x056B `
                            -LParam 0 `
                            -Post `
                            -Activate)
                        if ($sortieLines |
                                Where-Object { $_ -eq 'sent' }) {
                            $script:loadedCampSortieSent = $true
                            Write-Output ((
                                'loaded-battle checkpoint: sent native camp ' +
                                'sortie command handle={0} result={1}') -f
                                $sortieHandle, ($sortieLines -join ';'))
                        }
                    }
                }
                $readyLatestBegin = $readyTrace.LastIndexOf(
                    'hover-wait phase=begin', [StringComparison]::Ordinal)
                $readyLatestComplete = $readyTrace.LastIndexOf(
                    'hover-wait phase=complete', [StringComparison]::Ordinal)
                if ($readyLatestBegin -gt $readyLatestComplete) {
                    # A loaded checkpoint can resume at a native scripted
                    # dialogue rather than at the first rendered frame. The
                    # open hover wait is authoritative evidence that input is
                    # expected, so acknowledge only that exact wait. Never
                    # click an idle map merely to make a save appear playable.
                    if ($readyDialogueWaitCount -ge $StoryClicks) {
                        throw (('loaded battle advanced {0} dialogue waits ' +
                            'without reaching a player-controlled input phase') -f
                            $readyDialogueWaitCount)
                    }
                    $readyDialoguePoint = Get-LatestStoryClickPoint
                    if ($null -eq $readyDialoguePoint) {
                        $readyDialoguePoint = [pscustomobject] @{
                            X = 0x140
                            Y = 0xDC
                        }
                    }
                    Invoke-PlaythroughDialogueClick `
                        -X $readyDialoguePoint.X `
                        -Y $readyDialoguePoint.Y `
                        -RequireHoverCompletion
                    ++$readyDialogueWaitCount
                    Write-Output (('loaded-battle checkpoint: advanced ' +
                        'native dialogue wait {0}') -f $readyDialogueWaitCount)
                    # The timeout bounds a stall, not the total duration of a
                    # legitimate scripted scene. Every acknowledged native
                    # hover transition is observable progress, so give the
                    # next transition the same window instead of treating a
                    # long opening dialogue as a missing player-input phase.
                    $playthroughReadyDeadline =
                        (Get-Date).AddSeconds($readyTimeout)
                    continue
                }
                # Round entry publishes every configured friendly record, but
                # that does not mean the record can enter target selection.
                # Native 0x0043D538 rejects selection when record byte +0x0D
                # has mask 2 set or record byte +0x1E has mask 8 set. Wait for
                # a playable initial record instead of injecting a click into a
                # scripted or already-spent unit.
                $readyInitialCandidates = [regex]::Matches(
                    $readyTrace,
                    '(?m)^battle-initial-candidate unit=\d+ x=\d+ y=\d+ ' +
                    'selection_flags=(?<selection>\d+) ' +
                    'action_flags=(?<action>\d+)\r?$')
                $readyInitialCandidate = @($readyInitialCandidates |
                    Where-Object {
                        ([int] $_.Groups['selection'].Value -band 0x82) -eq 0 -and
                            ([int] $_.Groups['action'].Value -band 8) -eq 0
                    }).Count -gt 0
                $readyActiveCandidate = $readyTrace -match
                    'battle-active-candidate unit='
                $readyActionMenu = $readyWindows -match
                    'id=1287 class=Button .* visible=True'
                # The active-round entry publishes readiness after its first
                # cursor update and then remains inside the native input loop.
                # Initial unit masks are not a readiness predicate: the round
                # may legitimately resume after an earlier action, and the
                # original loop still waits for the player to hover, cancel or
                # open the round action dialog.
                $readyRoundReady = $readyTrace -match
                    '(?m)^battle-active-round ready\r?$'
                # Post-action candidates have already passed the native scan;
                # an already-open menu is likewise authoritative.
                $readyForInput = $readyInitialCandidate -or
                    $readyActiveCandidate -or $readyActionMenu -or
                    $readyRoundReady
                $readyDialogQuery = Get-LatestDialogActionQuery `
                    -TraceText $readyTrace
                $readyQueryAt = $readyTrace.LastIndexOf(
                    'dialog-action-query rows=', [StringComparison]::Ordinal)
                $readySelectedAt = $readyTrace.LastIndexOf(
                    'dialog-action-query selected=', [StringComparison]::Ordinal)
                if (-not $readyForInput -and
                        $null -ne $readyDialogQuery -and
                        $readyDialogQuery.Rows -ge 1 -and
                        $readyDialogQuery.PanelX -ge 0 -and
                        $readyQueryAt -gt $readySelectedAt) {
                    # A loaded checkpoint can resume before a scripted
                    # pre-battle choice, not only in the slot-10 camp. The
                    # opening R_01 story reaches a two-row choice before its
                    # first player-controlled round. A drawn choice owns
                    # input just like a text wait, so answer it with the same
                    # fresh-campaign policy (first row by default) instead of
                    # leaving the ready gate polling an input-blocked scene.
                    $script:storyTrace = [string] (Get-RuntimeTraceText)
                    Write-Output (('loaded-battle checkpoint: selecting ' +
                        'native campaign query rows={0} panel_x={1} row0={2}') -f
                        $readyDialogQuery.Rows, $readyDialogQuery.PanelX,
                        $readyDialogQuery.Row0)
                    $slot10ChoiceIndex = 0
                    if ($env:CAOCAO_SLOT10_CHOICE_INDEX) {
                        $slot10ChoiceIndex =
                            [int] $env:CAOCAO_SLOT10_CHOICE_INDEX
                    }
                    Invoke-DialogFirstChoice -Query $readyDialogQuery `
                        -ChoiceIndex $slot10ChoiceIndex
                    $playthroughReadyDeadline =
                        (Get-Date).AddSeconds($readyTimeout)
                    continue
                }
                if ($loadedCampCheckpoint -and
                        -not $script:sortieDialogConfirmed -and
                        $script:loadedCampSortieSent -and
                        $readyTrace -match 'template=000000EC') {
                    # The native sortie command gathers active records and
                    # opens the session selection dialog (template 0xEC).
                    # Its control 0x56C is unique to that dialog; command 1
                    # is the original confirm path in
                    # session_dialog_procedure.
                    $sessionDialogHandle =
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $readyWindows -ControlId 0x56C
                    if ($sessionDialogHandle -ne 0) {
                        $sessionConfirmLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -WindowHandle $sessionDialogHandle `
                            -ControlId 0 `
                            -Message 0x0111 `
                            -WParam 1 `
                            -LParam 0 `
                            -Post `
                            -Activate)
                        if ($sessionConfirmLines |
                                Where-Object { $_ -eq 'sent' }) {
                            $script:sortieDialogConfirmed = $true
                            Write-Output ((
                                'loaded-battle checkpoint: confirmed native ' +
                                'session selection dialog handle={0}') -f
                                $sessionDialogHandle)
                        }
                    }
                }
                if ($loadedCampCheckpoint -and
                        $script:sortieDialogConfirmed) {
                    # After the sortie roster is confirmed the camp script
                    # can open the native fixed confirmation dialog
                    # (template 0x0154) before the battle round starts.
                    # Its PE-defined confirm control is id 6; the recovered
                    # wrapper treats only a dialog result of 6 as success.
                    $readyConfirmation = Get-OpenReadableDialogDescriptor
                    if ($null -ne $readyConfirmation -and
                            [int] $readyConfirmation.Template -eq 0x0154 -and
                            [int] $script:campFixedConfirmations -lt 8) {
                        [void] (Invoke-OpenFixedConfirmation `
                            -Descriptor $readyConfirmation)
                        $script:campFixedConfirmations =
                            [int] $script:campFixedConfirmations + 1
                        Write-Output (('loaded-battle checkpoint: confirmed ' +
                            'native fixed dialog template=0154 count={0}') -f
                            $script:campFixedConfirmations)
                        $playthroughReadyDeadline =
                            (Get-Date).AddSeconds($readyTimeout)
                        Start-Sleep -Milliseconds 100
                        continue
                    }
                    if ($null -ne $readyConfirmation -and
                            [int] $readyConfirmation.Template -eq 0x0152 -and
                            [int] $script:campSaveDialogs -lt 4) {
                        # The pre-battle script can ask to save through the
                        # native slot selector (resource 0x0152). Complete it
                        # into the isolated sandbox slot 1 exactly like the
                        # main playthrough loop does, then keep waiting.
                        Write-Output ('loaded-battle checkpoint: completing ' +
                            'native save dialog resource 0x0152')
                        [void] (Invoke-OpenNativeSaveDialog -SlotIndex 0)
                        $script:campSaveDialogs =
                            [int] $script:campSaveDialogs + 1
                        # Saving returns the scenario to the camp menu: the
                        # Hanzhong camp runs sortie -> roster -> pre-battle
                        # story -> save prompt and then re-enters the camp
                        # loop, where the player picks sortie again to start
                        # the battle. Reset the sortie state so the camp
                        # windows are driven once more.
                        $script:loadedCampSortieSent = $false
                        $script:sortieDialogConfirmed = $false
                        $playthroughReadyDeadline =
                            (Get-Date).AddSeconds($readyTimeout)
                        Start-Sleep -Milliseconds 100
                        continue
                    }
                }
                if ($readyForInput) {
                    $playthroughReady = $true
                    # The pre-battle camp phase publishes its own
                    # battle-phase-state return state=2 sequence when the
                    # sortie story finishes (Hanzhong camp, slot 3). That is
                    # not the battle's terminal event. Rebase both terminal
                    # counters on the player-controlled round that is now
                    # live so the main loop only accepts events from the
                    # battle itself.
                    $playthroughTerminalBaseline =
                        Get-CumulativeTraceMatchCount `
                            -TraceText (Get-RuntimeTraceText) `
                            -Pattern $terminalPattern -Key 'battle-terminal'
                    $playthroughPostEncounterBaseline =
                        Get-CumulativeTraceMatchCount `
                            -TraceText (Get-RuntimeTraceText) `
                            -Pattern $postEncounterPattern `
                            -Key 'battle-post-encounter'
                    break
                }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $playthroughReadyDeadline)
            if (-not $playthroughReady) {
                $readyTail = Get-RuntimeTraceTailText -MaximumLength 65536
                $diagnosticLines = @([regex]::Split($readyTail, '\r?\n') |
                    Where-Object { -not [string]::IsNullOrWhiteSpace($_) } |
                    Select-Object -Last 16)
                throw (('battle did not enter a player-controlled input ' +
                    'phase within {0} seconds; last native events: {1}') -f
                    $readyTimeout, ($diagnosticLines -join ' | '))
            }
            Write-Output 'runtime checkpoint: battle input phase reached'
            Complete-AcceptancePhase -Name 'story-to-battle'

            if ($ExerciseLoadedBattle) {
                $loadedSaveBattleRoster = @(
                    Get-LiveBattleUnitRoster -IncludeInactive)
                $loadedSaveEnemyCells = @($loadedSaveBattleRoster |
                    Where-Object { $_.Side -eq 'enemy' -and $_.Active })
                $loadedSideEntries = @(
                    Get-LatestBattleSideUnitSnapshot -Boundary end)
                if ($loadedSideEntries.Count -eq 0) {
                    $loadedSideEntries = @(
                        Get-LatestBattleSideUnitSnapshot -Boundary begin)
                }
                $detectedEnemyUnits = @($loadedSaveBattleRoster |
                    Where-Object {
                        $_.Side -eq 'enemy' -and $_.Active
                    } |
                    ForEach-Object { [int] $_.Unit } |
                    Sort-Object -Unique)
                if ($detectedEnemyUnits.Count -eq 0) {
                    $detectedEnemyUnits = @($loadedSideEntries |
                        Where-Object { [int] $_.Unit -ge 35 } |
                        ForEach-Object { [int] $_.Unit } |
                        Sort-Object -Unique)
                    if ($detectedEnemyUnits.Count -eq 0) {
                        $loadedRenderedPositions =
                            Get-LatestRenderedUnitPositions
                        $detectedEnemyUnits = @(
                            $loadedRenderedPositions.Keys |
                                Where-Object { [int] $_ -ge 35 } |
                                ForEach-Object { [int] $_ } |
                                Sort-Object -Unique)
                    }
                }
                if ($detectedEnemyUnits.Count -gt 0) {
                    $enemyUnits = $detectedEnemyUnits
                    if ($objectiveUnitSlots.Count -eq 0) {
                        $selectedSaveName = 'Sv{0:d2}e.e5s' -f $LoadSlotIndex
                        $selectedSavePath = Join-Path $nativeDirectoryPath `
                            $selectedSaveName
                        $victoryTarget =
                            [CaoCaoAcceptanceResources]::ReadVictoryTarget(
                                $selectedSavePath)
                        $resolvedObjectiveUnits = @()
                        $resolvedIdentityIndex = -1
                        if (-not [string]::IsNullOrWhiteSpace($victoryTarget) -and
                                $victoryTarget -notmatch
                                    '所有敌人|全部敌人|敌军|敌全灭') {
                            $characterNames =
                                [CaoCaoAcceptanceResources]::ReadCharacterNames(
                                    (Join-Path $nativeDirectoryPath 'Data.e5'))
                            for ($characterIndex = 0;
                                    $characterIndex -lt
                                        $characterNames.Length;
                                    ++$characterIndex) {
                                if ([string]::Equals(
                                        [string] $characterNames[
                                            $characterIndex],
                                        $victoryTarget,
                                        [StringComparison]::Ordinal)) {
                                    $resolvedIdentityIndex =
                                        $characterIndex
                                    break
                                }
                            }
                            if ($resolvedIdentityIndex -ge 0) {
                                $resolvedObjectiveUnits = @(
                                    $loadedSaveBattleRoster |
                                        Where-Object {
                                            $_.Side -eq 'enemy' -and
                                                $_.Active -and
                                                [int] $_.Identity -eq
                                                    $resolvedIdentityIndex
                                        } |
                                        ForEach-Object { [int] $_.Unit } |
                                        Sort-Object -Unique)
                                if ($resolvedObjectiveUnits.Count -eq 0) {
                                    # A named victory target can be a hidden
                                    # enemy record that the scenario script
                                    # reveals later (configuration 1 or
                                    # coordinates 255,255 at battle start).
                                    # Keep its unit slot as the objective so
                                    # the gate waits for that commander rather
                                    # than demanding every ordinary enemy.
                                    $resolvedObjectiveUnits = @(
                                        $loadedSaveBattleRoster |
                                            Where-Object {
                                                $_.Side -eq 'enemy' -and
                                                    [int] $_.Identity -eq
                                                        $resolvedIdentityIndex
                                            } |
                                            ForEach-Object {
                                                [int] $_.Unit
                                            } |
                                            Sort-Object -Unique)
                                }
                            }
                        }
                        if ($resolvedObjectiveUnits.Count -gt 0) {
                            $objectiveUnitSlots =
                                @($resolvedObjectiveUnits)
                            $objectiveUnitsExplicit = $true
                            Write-Output (('runtime checkpoint: victory ' +
                                'target={0} identity={1} units={2}') -f
                                $victoryTarget, $resolvedIdentityIndex,
                                ($objectiveUnitSlots -join ','))
                        } else {
                            $objectiveUnitSlots = @($enemyUnits)
                        }
                    }
                    Write-Output (('runtime checkpoint: detected enemy ' +
                        'units {0}') -f ($enemyUnits -join ','))
                    $detectedEnemyNames = @($loadedSaveBattleRoster |
                        Where-Object {
                            $_.Side -eq 'enemy' -and $_.Active
                        } | ForEach-Object {
                            '{0}={1}/{2} id={3:x8}' -f [int] $_.Unit,
                                $_.Name, $_.CharacterName,
                                [uint32] $_.Identity
                        })
                    if ($detectedEnemyNames.Count -gt 0) {
                        Write-Output (('runtime checkpoint: detected enemy ' +
                            'names {0}') -f
                            ($detectedEnemyNames -join '; '))
                    }
                    $inactiveEnemyNames = @($loadedSaveBattleRoster |
                        Where-Object {
                            $_.Side -eq 'enemy' -and -not $_.Active
                        } | ForEach-Object {
                            '{0}={1}/{2} id={3:x8}' -f [int] $_.Unit,
                                $_.Name, $_.CharacterName,
                                [uint32] $_.Identity
                        })
                    if ($inactiveEnemyNames.Count -gt 0) {
                        Write-Output (('runtime checkpoint: inactive enemy ' +
                            'records {0}') -f
                            ($inactiveEnemyNames -join '; '))
                    }
                    $detectedFriendlyNames = @($loadedSaveBattleRoster |
                        Where-Object {
                            $_.Side -eq 'friendly' -and $_.Active
                        } | ForEach-Object {
                            '{0}={1}/{2} id={3:x8}' -f [int] $_.Unit,
                                $_.Name, $_.CharacterName,
                                [uint32] $_.Identity
                        })
                    if ($detectedFriendlyNames.Count -gt 0) {
                        Write-Output (('runtime checkpoint: detected ' +
                            'friendly names {0}') -f
                            ($detectedFriendlyNames -join '; '))
                    }
                    Write-Output (('runtime checkpoint: objective units ' +
                        '{0}') -f ($objectiveUnitSlots -join ','))
                }
                if ($loadedSaveEnemyCells.Count -gt 0) {
                    $enemyUnits = @($enemyUnits + @($loadedSaveEnemyCells |
                        ForEach-Object { [int] $_.Unit }) |
                        Sort-Object -Unique)
                    Write-Output (('runtime checkpoint: restored live ' +
                        'enemy roster {0}') -f ($enemyUnits -join ','))
                }
            }

            if ($CaptureBattleCheckpoint) {
                $battleCheckpointEvidence =
                    Save-PlaythroughBattleCheckpoint -SlotIndex 0
                Write-Output (('runtime checkpoint: battle saved to isolated ' +
                    'slot 1 at {0}') -f
                    $battleCheckpointEvidence.nativeDirectory)
                if ($CaptureBattleCheckpointOnly) {
                    $battleCheckpointCaptureOnlyCompleted = $true
                }
            }

            if ($LoadedBattleAttackOnly -and
                    -not $CaptureLoadedAttackCheckpoint) {
                $fastPositions = Get-LatestRenderedUnitPositions
                $fastStatuses = Get-LatestUnitStatuses
                $fastCandidates = @(Get-PlaythroughActiveUnits |
                    Where-Object {
                        $fastPositions.ContainsKey([int] $_) -and
                            (-not $fastStatuses.ContainsKey([int] $_) -or
                                $fastStatuses[[int] $_].Status -eq 7)
                    })
                $fastTargets = @($enemyUnits | Where-Object {
                    $fastPositions.ContainsKey([int] $_) -and
                        (-not $fastStatuses.ContainsKey([int] $_) -or
                            $fastStatuses[[int] $_].Hp -gt 0)
                })
                $fastPair = @($fastCandidates | ForEach-Object {
                    $fastUnit = [int] $_
                    $fastUnitPosition = $fastPositions[$fastUnit]
                    foreach ($fastTarget in $fastTargets) {
                        $fastTargetPosition = $fastPositions[[int] $fastTarget]
                        $fastDistance =
                            [Math]::Abs($fastUnitPosition.X -
                                $fastTargetPosition.X) +
                            [Math]::Abs($fastUnitPosition.Y -
                                $fastTargetPosition.Y)
                        if ($fastDistance -le 0x48) {
                            [pscustomobject] @{
                                Unit = $fastUnit
                                UnitX = $fastUnitPosition.X
                                UnitY = $fastUnitPosition.Y
                                Target = [int] $fastTarget
                                TargetX = $fastTargetPosition.X
                                TargetY = $fastTargetPosition.Y
                                Distance = $fastDistance
                            }
                        }
                    }
                } | Sort-Object Distance, Unit, Target | Select-Object -First 1)
                if ($fastPair.Count -eq 0) {
                    throw ('loaded attack checkpoint has no immediately ' +
                        'adjacent native target')
                }
                $fastAttackPair = $fastPair[0]
                $fastStarted = Start-PlaythroughUnitAction `
                    -Unit $fastAttackPair.Unit `
                    -X $fastAttackPair.UnitX `
                    -Y $fastAttackPair.UnitY
                if ($null -eq $fastStarted) {
                    throw 'loaded attack unit selection was interrupted by a dialog'
                }
                if (-not $fastStarted) {
                    throw 'loaded attack unit did not enter native target selection'
                }
                $fastDeltaX = [int] $fastStarted.X -
                    [int] $fastAttackPair.UnitX
                $fastDeltaY = [int] $fastStarted.Y -
                    [int] $fastAttackPair.UnitY
                $fastAttackPair.UnitX = [int] $fastStarted.X
                $fastAttackPair.UnitY = [int] $fastStarted.Y
                $fastAttackPair.TargetX = [int] $fastAttackPair.TargetX +
                    $fastDeltaX
                $fastAttackPair.TargetY = [int] $fastAttackPair.TargetY +
                    $fastDeltaY
                $fastWindows = Get-GameWindows
                $fastClient = Get-VisibleNativeGameClientSize `
                    -Windows $fastWindows
                if ($null -eq $fastClient) {
                    throw 'loaded attack client geometry is unavailable'
                }
                $fastOccupied = @($fastPositions.Values | ForEach-Object {
                    '{0},{1}' -f $_.X, $_.Y
                })
                $fastDestinations = @(
                    [pscustomobject] @{
                        X = $fastAttackPair.UnitX
                        Y = $fastAttackPair.UnitY
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.TargetX
                        Y = $fastAttackPair.TargetY - 0x30
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.TargetX
                        Y = $fastAttackPair.TargetY + 0x30
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.TargetX - 0x30
                        Y = $fastAttackPair.TargetY
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.TargetX + 0x30
                        Y = $fastAttackPair.TargetY
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.UnitX
                        Y = $fastAttackPair.UnitY - 0x30
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.UnitX + 0x30
                        Y = $fastAttackPair.UnitY
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.UnitX
                        Y = $fastAttackPair.UnitY + 0x30
                    },
                    [pscustomobject] @{
                        X = $fastAttackPair.UnitX - 0x30
                        Y = $fastAttackPair.UnitY
                    }) | Where-Object {
                        $_.X -ge 0x60 -and $_.Y -ge 0x98 -and
                            $_.X -lt ($fastClient.Width - 0x60) -and
                            $_.Y -lt ($fastClient.Height - 0x60) -and
                            ($fastOccupied -notcontains
                                ('{0},{1}' -f $_.X, $_.Y) -or
                                ([int] $_.X -eq [int] $fastAttackPair.UnitX -and
                                    [int] $_.Y -eq
                                        [int] $fastAttackPair.UnitY))
                    }
                $fastMoved = $false
                foreach ($fastDestination in $fastDestinations) {
                    $fastMoveResult = Invoke-PlaythroughDestination `
                        -X $fastDestination.X `
                        -Y $fastDestination.Y `
                        -Unit $fastAttackPair.Unit `
                        -AllowSelfCell:([int] $fastDestination.X -eq
                            [int] $fastAttackPair.UnitX -and
                            [int] $fastDestination.Y -eq
                            [int] $fastAttackPair.UnitY)
                    if ($null -eq $fastMoveResult) {
                        throw 'loaded attack movement was interrupted by a dialog'
                    }
                    if ($fastMoveResult) {
                        $fastMoved = $true
                        break
                    }
                }
                if (-not $fastMoved) {
                    throw 'loaded attack unit did not reach an adjacent action cell'
                }
                $fastMenuDeadline = (Get-Date).AddSeconds(5)
                do {
                    $fastWindows = Get-GameWindows
                    if ($fastWindows -match
                            'id=1291 class=Button .* visible=True') {
                        break
                    }
                    Start-Sleep -Milliseconds 50
                } while ((Get-Date) -lt $fastMenuDeadline)
                if ($fastWindows -notmatch
                        'id=1291 class=Button .* visible=True') {
                    throw 'loaded attack unit did not open the native action menu'
                }
                $fastAttack = Get-PlaythroughAttackResult -Output @(
                    Invoke-PlaythroughAttackAction `
                        -Unit $fastAttackPair.Unit `
                        -UnitX $fastAttackPair.UnitX `
                        -UnitY $fastAttackPair.UnitY `
                        -PriorityUnits $objectiveUnitSlots `
                        -AllowNativeMiss)
                if ($null -eq $fastAttack) {
                    throw 'loaded adjacent attack returned no native settlement'
                }
                $playthroughAttackAttempts = 1
                $fastAttackMissed = [bool] $fastAttack.Missed
                if ($fastAttackMissed) {
                    # combat_score (0x0043BC4B) checks action_probability
                    # (0x0043B4B0) before damage. A failed native roll returns
                    # zero, update_action_panel_secondary (0x00405889) emits
                    # no outgoing damage record, and finish_action_panel
                    # proceeds to the target counterattack. The same RNG
                    # sequence can therefore hit or miss when the original
                    # title loop reseeds from GetTickCount. Keep the focused
                    # gate faithful by accepting only the exact zero-score
                    # target panel plus a completed native action.
                    $playthroughNativeMisses = 1
                } else {
                    $playthroughAttacks += $fastAttack
                }
                $playthroughActions += 2
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'single-attack'
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    attack = [ordered] @{
                        attacker = $fastAttack.Attacker
                        target = $fastAttack.Target
                        targetX = $fastAttack.X
                        targetY = $fastAttack.Y
                        hpBefore = $fastAttack.Before
                        hpAfter = $fastAttack.After
                        missed = $fastAttackMissed
                        settlementSeconds = $fastAttack.SettlementSeconds
                    }
                    inputRestored = $true
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('single attack checkpoint: attacker={0} ' +
                    'target={1} HP={2}->{3} missed={4}') -f
                    $fastAttack.Attacker, $fastAttack.Target,
                    $fastAttack.Before, $fastAttack.After, $fastAttackMissed)
            } elseif ($LoadedBattleUnitActionOnly) {
                $actionTraceBefore = Get-RuntimeTraceText
                $actionPositions = Get-LatestRenderedUnitPositions
                $actionStatuses = Get-LatestUnitStatuses
                $actionCandidates = @(Get-PlaythroughActiveUnits |
                    Where-Object {
                        $actionPositions.ContainsKey([int] $_) -and
                            (-not $actionStatuses.ContainsKey([int] $_) -or
                                $actionStatuses[[int] $_].Status -eq 7)
                    })
                # The round-entry scan publishes records before
                # 0x0043D538 applies the selection masks at +0x0D and
                # +0x1E. Until a post-action candidate count is available,
                # drive target selection from the records that function can
                # actually accept instead of the first address-order record.
                if ($actionTraceBefore -notmatch
                        '(?m)^battle-active-candidate-count value=') {
                    $actionRoundAt = $actionTraceBefore.LastIndexOf(
                        'battle-active-round enter',
                        [StringComparison]::Ordinal)
                    $actionRoundStart = if ($actionRoundAt -ge 0) {
                        $actionRoundAt
                    } else {
                        0
                    }
                    $actionRoundWindow =
                        $actionTraceBefore.Substring($actionRoundStart)
                    $actionSelectableUnits = @([regex]::Matches(
                        $actionRoundWindow,
                        '(?m)^battle-initial-candidate ' +
                        'unit=(?<unit>\d+) ' +
                        'x=\d+ y=\d+ ' +
                        'selection_flags=(?<selection>\d+) ' +
                        'action_flags=(?<action>\d+)\r?$') |
                        Where-Object {
                            ([int] $_.Groups['selection'].Value -band 0x82) -eq 0 -and
                                ([int] $_.Groups['action'].Value -band 8) -eq 0
                        } | ForEach-Object {
                            [int] $_.Groups['unit'].Value
                        })
                    $actionCandidates = @($actionCandidates |
                        Where-Object {
                            $actionSelectableUnits -contains [int] $_
                        })
                }
                if ($actionCandidates.Count -eq 0) {
                    throw ('loaded battle has no active candidate with a ' +
                        'rendered map position')
                }
                $actionUnit = [int] $actionCandidates[0]
                $actionPosition = $actionPositions[$actionUnit]
                $actionBeginPattern =
                    '(?m)^battle-unit-action begin unit=' +
                    [regex]::Escape([string] $actionUnit) + '\r?$'
                $actionBeginsBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $actionTraceBefore -Pattern $actionBeginPattern
                $unitActionStarted = Start-PlaythroughUnitAction `
                    -Unit $actionUnit `
                    -X $actionPosition.X `
                    -Y $actionPosition.Y
                if ($null -eq $unitActionStarted) {
                    throw 'loaded battle unit selection was interrupted by a dialog'
                }
                if (-not $unitActionStarted) {
                    throw 'loaded battle unit did not enter native target selection'
                }
                $actionPosition = [pscustomobject] @{
                    X = [int] $unitActionStarted.X
                    Y = [int] $unitActionStarted.Y
                }
                # This mirrors the original ordering: the first click selects
                # the unit and exposes its range; a destination click animates
                # movement and only then opens the action menu.
                $actionWindows = Get-GameWindows
                $actionClient = Get-VisibleNativeGameClientSize `
                    -Windows $actionWindows
                if ($null -eq $actionClient) {
                    throw 'loaded battle client geometry is unavailable'
                }
                # Some legitimate saves resume with the current-cell action
                # menu already open (zero movement budget or a menu-state
                # checkpoint). In that case the action begin marker is the
                # complete transition and no destination click is required.
                $unitActionMenuVisible = [bool] ($actionWindows -match
                    'id=1287 class=Button .* visible=True')
                $occupiedActionPositions = @($actionPositions.Values |
                    ForEach-Object { '{0},{1}' -f $_.X, $_.Y })
                $actionDestinations = @(
                    [pscustomobject] @{
                        X = $actionPosition.X
                        Y = $actionPosition.Y - 0x30
                    },
                    [pscustomobject] @{
                        X = $actionPosition.X + 0x30
                        Y = $actionPosition.Y
                    },
                    [pscustomobject] @{
                        X = $actionPosition.X
                        Y = $actionPosition.Y + 0x30
                    },
                    [pscustomobject] @{
                        X = $actionPosition.X - 0x30
                        Y = $actionPosition.Y
                    }) | Where-Object {
                        $_.X -ge 0x60 -and $_.Y -ge 0x98 -and
                            $_.X -lt ($actionClient.Width - 0x60) -and
                            $_.Y -lt ($actionClient.Height - 0x60) -and
                            $occupiedActionPositions -notcontains
                                ('{0},{1}' -f $_.X, $_.Y)
                    }
                $actionDestination = if ($unitActionMenuVisible) {
                    $actionPosition
                } else {
                    $null
                }
                if (-not $unitActionMenuVisible) {
                    foreach ($candidateDestination in $actionDestinations) {
                        $movedToDestination = Invoke-PlaythroughDestination `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y `
                            -Unit $actionUnit
                        if ($null -eq $movedToDestination) {
                            throw 'loaded battle movement was interrupted by a dialog'
                        }
                        if ($movedToDestination) {
                            $actionDestination = $candidateDestination
                            break
                        }
                    }
                }
                if ($null -eq $actionDestination) {
                    throw 'loaded battle unit did not move to a reachable destination'
                }

                $unitActionMenuVisible = $false
                $unitActionMenuDeadline = (Get-Date).AddSeconds(5)
                do {
                    $actionWindows = Get-GameWindows
                    $unitActionMenuVisible = [bool] ($actionWindows -match
                        'id=1291 class=Button .* visible=True')
                    if ($unitActionMenuVisible) { break }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $unitActionMenuDeadline)
                if (-not $unitActionMenuVisible) {
                    throw 'loaded battle unit did not open the native action menu'
                }

                $movementCancelInputDelta = 0
                $movementActionEndsDelta = 0
                $movementBattleInputResumed = $false
                $restoredActionPosition = $null
                if ($LoadedBattleMovementCancelOnly) {
                    $cancelTraceBefore = Get-RuntimeTraceText
                    $cancelInputBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceBefore `
                        -Pattern 'selected-unit-action input=255'
                    $cancelEndBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceBefore `
                        -Pattern 'battle-unit-action end unit=' `
                        -Key 'battle-unit-action-end'
                    $cancelRenderBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceBefore `
                        -Pattern 'render-map-unit '
                    $cancelHoverBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceBefore `
                        -Pattern 'hover-wait phase=begin'

                    # Resource 0x117 contains the native IDCANCEL button
                    # (control 2). This is the same control path used by the
                    # full-stage cancellation gate, but it starts from the
                    # loaded actionable checkpoint instead of replaying story.
                    $movementCancelPosition =
                        ((10 -band 0xffff) -shl 16) -bor
                            (40 -band 0xffff)
                    $cancelLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 2 `
                        -WindowMatchControlId 1287 `
                        -LParam $movementCancelPosition `
                        -LeftClick `
                        -Post `
                        -Activate)
                    if (-not ($cancelLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('loaded battle movement cancel failed: ' +
                            ($cancelLines -join '; '))
                    }

                    $cancelDeadline = (Get-Date).AddSeconds(15)
                    $cancelInputObserved = $false
                    do {
                        Start-Sleep -Milliseconds 100
                        $cancelTrace = Get-RuntimeTraceText
                        $cancelInputAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTrace `
                            -Pattern 'selected-unit-action input=255'
                        $cancelWindows = Get-GameWindows
                        if ($cancelInputAfter -gt $cancelInputBefore -and
                                $cancelWindows -notmatch
                                    'id=1287 class=Button .* visible=True') {
                            $cancelInputObserved = $true
                            break
                        }
                    } while ((Get-Date) -lt $cancelDeadline)
                    if (-not $cancelInputObserved) {
                        throw ('loaded battle movement cancellation did not ' +
                            'reach the native 0xFF restoration branch')
                    }

                    $cancelTraceAfter = Get-RuntimeTraceText
                    $restoredPositions = Get-LatestRenderedUnitPositions
                    if (-not $restoredPositions.ContainsKey($actionUnit)) {
                        throw ('cancelled unit {0} disappeared from the map' -f
                            $actionUnit)
                    }
                    $restoredActionPosition = $restoredPositions[$actionUnit]
                    if ($restoredActionPosition.X -ne $actionPosition.X -or
                            $restoredActionPosition.Y -ne $actionPosition.Y) {
                        throw ('cancelled unit {0} did not immediately return ' +
                            'to {1},{2}; latest render was {3},{4}' -f
                            $actionUnit, $actionPosition.X, $actionPosition.Y,
                            $restoredActionPosition.X,
                            $restoredActionPosition.Y)
                    }
                    $cancelInputAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceAfter `
                        -Pattern 'selected-unit-action input=255'
                    $cancelEndAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceAfter `
                        -Pattern 'battle-unit-action end unit=' `
                        -Key 'battle-unit-action-end'
                    $cancelRenderAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceAfter `
                        -Pattern 'render-map-unit '
                    $cancelHoverAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $cancelTraceAfter `
                        -Pattern 'hover-wait phase=begin'
                    if ($cancelEndAfter -le $cancelEndBefore) {
                        throw ('loaded battle cancellation produced no native ' +
                            'action completion')
                    }
                    $movementBattleInputResumed =
                        $cancelRenderAfter -gt $cancelRenderBefore -or
                        $cancelHoverAfter -gt $cancelHoverBefore
                    if (-not $movementBattleInputResumed) {
                        throw ('battle input loop did not resume after loaded ' +
                            'battle movement cancellation')
                    }
                    $movementCancelInputDelta =
                        $cancelInputAfter - $cancelInputBefore
                    $movementActionEndsDelta =
                        $cancelEndAfter - $cancelEndBefore
                } else {
                    $actionEndBefore = Get-CumulativeTraceMatchCount `
                        -TraceText (Get-RuntimeTraceText) `
                        -Pattern 'battle-unit-action end unit=' `
                        -Key 'battle-unit-action-end'
                    if (-not (Invoke-PlaythroughWaitAction)) {
                        throw 'loaded battle wait command did not complete'
                    }
                    $movementActionEndsDelta = 1
                }
                $actionTraceAfter = Get-RuntimeTraceText
                $actionBeginsAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $actionTraceAfter -Pattern $actionBeginPattern
                $actionEndsAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $actionTraceAfter `
                    -Pattern 'battle-unit-action end unit=' `
                    -Key 'battle-unit-action-end'
                if ($actionBeginsAfter -le $actionBeginsBefore) {
                    throw 'loaded battle gate produced no native unit action'
                }
                if (-not $LoadedBattleMovementCancelOnly -and
                        $actionEndsAfter -le $actionEndBefore) {
                    throw 'loaded battle wait command produced no native action completion'
                }
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = if ($LoadedBattleMovementCancelOnly) {
                        'movement-cancellation-restored'
                    } else {
                        'unit-action-completed'
                    }
                    loadSlotIndex = $LoadSlotIndex
                    unit = $actionUnit
                    unitX = $actionPosition.X
                    unitY = $actionPosition.Y
                    destinationX = $actionDestination.X
                    destinationY = $actionDestination.Y
                    actionMenuVisible = $unitActionMenuVisible
                    actionBegins = $actionBeginsAfter - $actionBeginsBefore
                    actionEnds = if ($LoadedBattleMovementCancelOnly) {
                        $movementActionEndsDelta
                    } else {
                        $actionEndsAfter - $actionEndBefore
                    }
                    cancellationInput = $movementCancelInputDelta
                    restoredX = if ($null -eq $restoredActionPosition) {
                        $null
                    } else {
                        $restoredActionPosition.X
                    }
                    restoredY = if ($null -eq $restoredActionPosition) {
                        $null
                    } else {
                        $restoredActionPosition.Y
                    }
                    battleInputResumed = $movementBattleInputResumed
                    startedAtUtc = $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
                }
                if ($LoadedBattleMovementCancelOnly) {
                    Write-Output (('loaded-battle movement-cancel checkpoint: ' +
                        'unit={0} destination={1},{2} restored={3},{4} ' +
                        'native-0xFF=true input-resumed=true') -f
                        $actionUnit, $actionDestination.X,
                        $actionDestination.Y, $actionPosition.X,
                        $actionPosition.Y)
                } else {
                    Write-Output (('loaded-battle unit-action checkpoint: unit={0} ' +
                        'position={1},{2} menu=true wait=true') -f
                        $actionUnit, $actionPosition.X, $actionPosition.Y)
                }
            } elseif ($LoadedBattleEnemyRoundOverlapOnly) {
                $enemyGateTrace = Get-RuntimeTraceText
                $enemyGateRoundBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $enemyGateTrace `
                    -Pattern 'battle-active-round enter' `
                    -Key 'battle-active-round'
                $enemyGateSideBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $enemyGateTrace `
                    -Pattern 'battle-side-round phase=0'
                $enemyGateSideEndBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $enemyGateTrace `
                    -Pattern 'battle-side-round end '
                $enemyGateOverlapBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $enemyGateTrace `
                    -Pattern 'battle-side-overlap '
                $enemyGateOccupancyMismatchBefore =
                    Get-CumulativeTraceMatchCount `
                        -TraceText $enemyGateTrace `
                        -Pattern 'battle-side-occupancy-mismatch '
                # The initial-candidate scan describes the current friendly
                # side even after some units have already acted. Units outside
                # this roster are opponents whose final coordinates must remain
                # unique after their native movement sequence.
                $roundMarker = 'battle-active-round enter'
                $roundOffset = $enemyGateTrace.LastIndexOf(
                    $roundMarker, [StringComparison]::Ordinal)
                $roundTrace = if ($roundOffset -ge 0) {
                    $enemyGateTrace.Substring($roundOffset)
                } else {
                    $enemyGateTrace
                }
                $friendlyUnits = @([regex]::Matches(
                    $roundTrace,
                    '(?m)^battle-initial-candidate unit=(?<unit>\d+) ') |
                    ForEach-Object {
                        [int] $_.Groups['unit'].Value
                    } | Select-Object -Unique)
                if ($friendlyUnits.Count -eq 0) {
                    $friendlyUnits = @(Get-PlaythroughActiveUnits)
                }
                $enemyGatePending = @([regex]::Matches(
                    $roundTrace,
                    '(?m)^battle-initial-candidate unit=(?<unit>\d+) ' +
                    'x=(?<x>\d+) y=(?<y>\d+) ' +
                    'selection_flags=\d+ action_flags=\d+\r?$') |
                    ForEach-Object {
                        [pscustomobject] @{
                            Unit = [int] $_.Groups['unit'].Value
                            X = [int] $_.Groups['x'].Value
                            Y = [int] $_.Groups['y'].Value
                        }
                    } | Sort-Object Unit -Unique)
                $enemyGateOccupied = @{}
                foreach ($initialCandidate in [regex]::Matches(
                        $roundTrace,
                        '(?m)^battle-initial-candidate unit=\d+ ' +
                        'x=(?<x>\d+) y=(?<y>\d+) ')) {
                    $occupiedKey = '{0},{1}' -f
                        $initialCandidate.Groups['x'].Value,
                        $initialCandidate.Groups['y'].Value
                    $enemyGateOccupied[$occupiedKey] = $true
                }

                $enemyGateStarted = Get-Date
                $enemyGateDeadline = $enemyGateStarted.AddSeconds(
                    $LoadedBattleEnemyRoundTimeoutSeconds)
                $enemyGateWaits = 0
                $enemyGateScrolls = 0
                $enemyGateSideObserved = Invoke-PlaythroughEndFriendlyRound
                if (-not $enemyGateSideObserved) {
                    throw 'native end-of-round input did not start the enemy side'
                }
                while (-not $enemyGateSideObserved -and
                        (Get-Date) -lt $enemyGateDeadline) {
                    $enemyGateTrace = Get-RuntimeTraceText
                    $enemyGateSideAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $enemyGateTrace `
                        -Pattern 'battle-side-round phase=0'
                    if ($enemyGateSideAfter -gt $enemyGateSideBefore) {
                        $enemyGateSideObserved = $true
                        break
                    }
                    if ((Get-GameWindows) -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'loaded battle enemy gate found an unexpected open action menu'
                    }

                    $enemyGateCells = @($enemyGatePending)
                    if ($enemyGateCells.Count -eq 0) {
                        Start-Sleep -Milliseconds 100
                        continue
                    }
                    $enemyGateTransform = Get-LatestMapCursorTransform
                    if ($null -eq $enemyGateTransform) {
                        throw 'loaded battle map coordinate transform is unavailable'
                    }
                    $enemyGateClient = Get-VisibleNativeGameClientSize `
                        -Windows (Get-GameWindows)
                    if ($null -eq $enemyGateClient) {
                        throw 'loaded battle client geometry is unavailable'
                    }
                    $enemyGateSelectedCell = $null
                    $enemyGatePosition = $null
                    foreach ($enemyGateCell in $enemyGateCells) {
                        $candidatePoint = Convert-MapCellToClientPoint `
                            -X $enemyGateCell.X -Y $enemyGateCell.Y `
                            -Transform $enemyGateTransform -Center
                        if ($candidatePoint.X -ge
                                ($enemyGateTransform.ViewportLeft + 0x30) -and
                                $candidatePoint.Y -ge
                                ($enemyGateTransform.ViewportTop + 0x30) -and
                                $candidatePoint.X -lt
                                    ($enemyGateTransform.ViewportLeft +
                                        $enemyGateTransform.ViewportWidth -
                                        0x30) -and
                                $candidatePoint.Y -lt
                                    ($enemyGateTransform.ViewportTop +
                                        $enemyGateTransform.ViewportHeight -
                                        0x30)) {
                            $enemyGateSelectedCell = $enemyGateCell
                            $enemyGatePosition = $candidatePoint
                            break
                        }
                    }
                    if ($null -eq $enemyGateSelectedCell) {
                        if (++$enemyGateScrolls -gt 32) {
                            throw 'map camera did not expose a remaining friendly candidate'
                        }
                        $scrollTarget = Convert-MapCellToClientPoint `
                            -X $enemyGateCells[0].X `
                            -Y $enemyGateCells[0].Y `
                            -Transform $enemyGateTransform -Center
                        $viewportRight = $enemyGateTransform.ViewportLeft +
                            $enemyGateTransform.ViewportWidth
                        $viewportBottom = $enemyGateTransform.ViewportTop +
                            $enemyGateTransform.ViewportHeight
                        $scrollX = $enemyGateTransform.ViewportLeft +
                            $enemyGateTransform.ViewportWidth / 2
                        $scrollY = $enemyGateTransform.ViewportTop +
                            $enemyGateTransform.ViewportHeight / 2
                        if ($scrollTarget.Y -lt
                                $enemyGateTransform.ViewportTop) {
                            $scrollY = $enemyGateTransform.ViewportTop
                        } elseif ($scrollTarget.Y -ge $viewportBottom) {
                            $scrollY = $viewportBottom - 1
                        } elseif ($scrollTarget.X -lt
                                $enemyGateTransform.ViewportLeft) {
                            $scrollX = $enemyGateTransform.ViewportLeft
                        } elseif ($scrollTarget.X -ge $viewportRight) {
                            $scrollX = $viewportRight - 1
                        } else {
                            $scrollY = $enemyGateTransform.ViewportTop
                        }
                        $scrollX = [int] $scrollX
                        $scrollY = [int] $scrollY
                        $scrollPacked = (($scrollY -band 0xffff) -shl 16) -bor
                            ($scrollX -band 0xffff)
                        $scrollSafeX = if ($scrollX -gt 0) {
                            $scrollX - 1
                        } else {
                            $scrollX + 1
                        }
                        $scrollSafePacked =
                            (($scrollY -band 0xffff) -shl 16) -bor
                                ($scrollSafeX -band 0xffff)
                        $scrollSafeLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 0 `
                            -WindowMatchControlId 113 `
                            -Message 0x0200 `
                            -LParam $scrollSafePacked `
                            -MoveCursor `
                            -Activate)
                        if (-not ($scrollSafeLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('map camera scroll prime command failed: ' +
                                ($scrollSafeLines -join '; '))
                        }
                        $scrollLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 0 `
                            -WindowMatchControlId 113 `
                            -Message 0x0200 `
                            -LParam $scrollPacked `
                            -MoveCursor `
                            -Activate)
                        if (-not ($scrollLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('map camera scroll command failed: ' +
                                ($scrollLines -join '; '))
                        }
                        Start-Sleep -Milliseconds 300
                        continue
                    }
                    $enemyGateUnit = [int] $enemyGateSelectedCell.Unit
                    Write-Output (('loaded-battle enemy-round candidate: unit={0} ' +
                        'cell={1},{2} point={3},{4}') -f
                        $enemyGateUnit, $enemyGateSelectedCell.X,
                        $enemyGateSelectedCell.Y, $enemyGatePosition.X,
                        $enemyGatePosition.Y)
                    $enemyGateStartedUnit = Start-PlaythroughUnitAction `
                        -Unit $enemyGateUnit `
                        -X $enemyGatePosition.X `
                        -Y $enemyGatePosition.Y
                    if ($null -eq $enemyGateStartedUnit) {
                        throw 'loaded battle enemy gate was interrupted by a dialog'
                    }
                    if (-not $enemyGateStartedUnit) {
                        throw ('loaded battle unit {0} did not enter target ' +
                            'selection while closing the friendly round' -f
                            $enemyGateUnit)
                    }
                    $enemyGateTargetTransform = $enemyGateStartedUnit.Transform
                    if ($null -eq $enemyGateTargetTransform) {
                        throw 'loaded battle target coordinate transform is unavailable'
                    }
                    $enemyGateWaited = $false
                    $enemyGateDestinationCells = @(
                        foreach ($distance in 1..6) {
                            foreach ($offsetX in -$distance..$distance) {
                                $offsetY = $distance -
                                    [Math]::Abs($offsetX)
                                foreach ($signedY in @($offsetY, -$offsetY)) {
                                    $targetCellX = $enemyGateSelectedCell.X +
                                        $offsetX
                                    $targetCellY = $enemyGateSelectedCell.Y +
                                        $signedY
                                    if ($targetCellX -lt 0 -or
                                            $targetCellY -lt 0) {
                                        continue
                                    }
                                    $targetKey = '{0},{1}' -f
                                        $targetCellX, $targetCellY
                                    if ($enemyGateOccupied.ContainsKey(
                                            $targetKey)) {
                                        continue
                                    }
                                    [pscustomobject] @{
                                        X = $targetCellX
                                        Y = $targetCellY
                                    }
                                }
                            }
                        })
                    $enemyGateDestinationCells = @(
                        $enemyGateDestinationCells |
                            Sort-Object X, Y -Unique)
                    $enemyGateTargetCell = $null
                    foreach ($candidateTargetCell in
                            $enemyGateDestinationCells) {
                        $enemyGateTargetPoint = Convert-MapCellToClientPoint `
                            -X $candidateTargetCell.X `
                            -Y $candidateTargetCell.Y `
                            -Transform $enemyGateTargetTransform
                        if ($enemyGateTargetPoint.X -lt
                                ($enemyGateTargetTransform.ViewportLeft + 0x30) -or
                                $enemyGateTargetPoint.Y -lt
                                ($enemyGateTargetTransform.ViewportTop + 0x30) -or
                                $enemyGateTargetPoint.X -ge
                                    ($enemyGateTargetTransform.ViewportLeft +
                                        $enemyGateTargetTransform.ViewportWidth -
                                        0x30) -or
                                $enemyGateTargetPoint.Y -ge
                                    ($enemyGateTargetTransform.ViewportTop +
                                        $enemyGateTargetTransform.ViewportHeight -
                                        0x30)) {
                            continue
                        }
                        $enemyGateAttempt = Invoke-PlaythroughDestination `
                            -X $enemyGateTargetPoint.X `
                            -Y $enemyGateTargetPoint.Y `
                            -Unit $enemyGateUnit
                        if ($null -eq $enemyGateAttempt) {
                            throw ('loaded battle enemy gate was interrupted ' +
                                'while moving unit {0}' -f $enemyGateUnit)
                        }
                        if ($enemyGateAttempt) {
                            $enemyGateTargetCell = $candidateTargetCell
                            $enemyGateWaited = $true
                            break
                        }
                    }
                    if (-not $enemyGateWaited) {
                        throw ('loaded battle unit {0} found no adjacent ' +
                            'action destination' -f $enemyGateUnit)
                    }
                    if (-not (Invoke-PlaythroughWaitAction)) {
                        throw ('loaded battle wait command did not complete ' +
                            'for unit {0}' -f $enemyGateUnit)
                    }
                    $oldOccupiedKey = '{0},{1}' -f
                        $enemyGateSelectedCell.X, $enemyGateSelectedCell.Y
                    [void] $enemyGateOccupied.Remove($oldOccupiedKey)
                    $newOccupiedKey = '{0},{1}' -f
                        $enemyGateTargetCell.X, $enemyGateTargetCell.Y
                    $enemyGateOccupied[$newOccupiedKey] = $true
                    $enemyGatePending = @($enemyGatePending |
                        Where-Object Unit -ne $enemyGateUnit)
                    ++$enemyGateWaits
                }
                if (-not $enemyGateSideObserved) {
                    throw (('friendly round did not hand control to the enemy ' +
                        'side within {0} seconds after {1} wait actions') -f
                        $LoadedBattleEnemyRoundTimeoutSeconds,
                        $enemyGateWaits)
                }
                $enemyGateMaximumRounds = if (
                    $LoadedBattleEnemyRoundSweep) { 8 } else { 1 }
                $enemyGateRoundsObserved = 0
                $enemyGateInitialEntries = @()
                $enemyGateFinalEntries = @()
                $enemyGateOverlaps = @()
                $movedEnemyUnits = @()
                while ($enemyGateRoundsObserved -lt
                        $enemyGateMaximumRounds) {
                    ++$enemyGateRoundsObserved
                    $enemyGateInitialEntries =
                        @(Get-LatestBattleSideUnitSnapshot -Boundary begin)
                    if ($enemyGateInitialEntries.Count -eq 0) {
                        throw 'enemy round begin snapshot contains no active units'
                    }
                    $enemyGateInitialPositions = @{}
                    foreach ($entry in $enemyGateInitialEntries) {
                        $enemyGateInitialPositions[$entry.Unit] = $entry
                    }

                    $enemyGateSideEndObserved = $false
                    $enemyGateSideHoverBegin = 0
                    do {
                        Start-Sleep -Milliseconds 100
                        $enemyGateTrace = Get-RuntimeTraceText
                        $enemyGateSideEndAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $enemyGateTrace `
                            -Pattern 'battle-side-round end '
                        if ($enemyGateSideEndAfter -gt
                                $enemyGateSideEndBefore) {
                            $enemyGateSideEndObserved = $true
                            break
                        }
                        $enemyGateCurrentHoverBegin =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $enemyGateTrace `
                                -Pattern 'hover-wait phase=begin' `
                                -Key 'hover-wait-begin'
                        $enemyGateCurrentHoverComplete =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $enemyGateTrace `
                                -Pattern 'hover-wait phase=complete' `
                                -Key 'hover-wait-complete'
                        if ($enemyGateCurrentHoverBegin -gt
                                $enemyGateCurrentHoverComplete -and
                                $enemyGateCurrentHoverBegin -gt
                                    $enemyGateSideHoverBegin) {
                            # Enemy actions can emit a recovered dialogue or
                            # result sequence that blocks in the native hover
                            # wait. It is user-facing progression, not enemy
                            # movement completion, so acknowledge the exact
                            # open wait before continuing to the side-round end.
                            $enemyGateSideHoverBegin =
                                $enemyGateCurrentHoverBegin
                            $enemyGateDialoguePoint =
                                Get-LatestStoryClickPoint
                            $enemyGateDialogueX = if (
                                $null -ne $enemyGateDialoguePoint) {
                                $enemyGateDialoguePoint.X
                            } else {
                                0x140
                            }
                            $enemyGateDialogueY = if (
                                $null -ne $enemyGateDialoguePoint) {
                                $enemyGateDialoguePoint.Y
                            } else {
                                0xDC
                            }
                            Invoke-PlaythroughDialogueClick `
                                -X $enemyGateDialogueX `
                                -Y $enemyGateDialogueY `
                                -RequireHoverCompletion
                            Start-Sleep -Milliseconds 250
                        }
                    } while ((Get-Date) -lt $enemyGateDeadline)
                    if (-not $enemyGateSideEndObserved) {
                        throw 'enemy side round did not finish'
                    }
                    $enemyGateTrace = Get-RuntimeTraceText
                    $enemyGateOverlapAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $enemyGateTrace `
                        -Pattern 'battle-side-overlap '
                    if ($enemyGateOverlapAfter -gt
                            $enemyGateOverlapBefore) {
                        throw (('enemy side round produced {0} transient ' +
                            'overlap checks') -f
                            ($enemyGateOverlapAfter -
                                $enemyGateOverlapBefore))
                    }
                    $enemyGateOccupancyMismatchAfter =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $enemyGateTrace `
                            -Pattern 'battle-side-occupancy-mismatch '
                    if ($enemyGateOccupancyMismatchAfter -gt
                            $enemyGateOccupancyMismatchBefore) {
                        throw (('enemy side round produced {0} occupancy ' +
                            'marker mismatches') -f
                            ($enemyGateOccupancyMismatchAfter -
                                $enemyGateOccupancyMismatchBefore))
                    }

                    $enemyGateResumeSeconds =
                        $LoadedBattleEnemyRoundTimeoutSeconds
                    $enemyGateResumeDeadline = (Get-Date).AddSeconds(
                        $enemyGateResumeSeconds)
                    $enemyGateLastHoverBegin = 0
                    do {
                        Start-Sleep -Milliseconds 100
                        $enemyGateTrace = Get-RuntimeTraceText
                        $enemyGateRoundAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $enemyGateTrace `
                            -Pattern 'battle-active-round enter' `
                            -Key 'battle-active-round'
                        if ($enemyGateRoundAfter -le $enemyGateRoundBefore) {
                            $enemyGateHoverBegin = Get-CumulativeTraceMatchCount `
                                -TraceText $enemyGateTrace `
                                -Pattern 'hover-wait phase=begin' `
                                -Key 'hover-wait-begin'
                            $enemyGateHoverComplete =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText $enemyGateTrace `
                                    -Pattern 'hover-wait phase=complete' `
                                    -Key 'hover-wait-complete'
                            if ($enemyGateHoverBegin -gt
                                    $enemyGateHoverComplete -and
                                    $enemyGateHoverBegin -gt
                                        $enemyGateLastHoverBegin) {
                                # Post-round scripts use the same blocking
                                # hover wait as dialogue. A scenario may run one
                                # before returning to the next friendly round,
                                # so acknowledging it is part of the native
                                # transition rather than a reason to fail.
                                $enemyGateLastHoverBegin =
                                    $enemyGateHoverBegin
                                $enemyGateDialoguePoint =
                                    Get-LatestStoryClickPoint
                                $enemyGateDialogueX = if (
                                    $null -ne $enemyGateDialoguePoint) {
                                    $enemyGateDialoguePoint.X
                                } else {
                                    0x140
                                }
                                $enemyGateDialogueY = if (
                                    $null -ne $enemyGateDialoguePoint) {
                                    $enemyGateDialoguePoint.Y
                                } else {
                                    0xDC
                                }
                                Invoke-PlaythroughDialogueClick `
                                    -X $enemyGateDialogueX `
                                    -Y $enemyGateDialogueY `
                                    -RequireHoverCompletion
                                Start-Sleep -Milliseconds 250
                            }
                        }
                    } while ($enemyGateRoundAfter -le $enemyGateRoundBefore -and
                        (Get-Date) -lt $enemyGateResumeDeadline)
                    if ($enemyGateRoundAfter -le $enemyGateRoundBefore) {
                        throw ('battle did not resume a friendly round after ' +
                            'enemy movement')
                    }

                    $enemyGateFinalEntries =
                        @(Get-LatestBattleSideUnitSnapshot -Boundary end)
                    if ($enemyGateFinalEntries.Count -eq 0) {
                        throw 'enemy round end snapshot contains no active units'
                    }
                    $enemyGateOverlaps = @($enemyGateFinalEntries |
                        Where-Object {
                            $_.Config -ne 3 -and $_.Status -ne 7
                        } |
                        Group-Object { '{0},{1}' -f $_.X, $_.Y } |
                        Where-Object Count -gt 1)
                    if ($enemyGateOverlaps.Count -gt 0) {
                        $overlapDescriptions = @($enemyGateOverlaps |
                            ForEach-Object {
                                '{0}:units={1}' -f $_.Name,
                                    (($_.Group.Unit | Sort-Object) -join ',')
                            })
                        throw ('enemy round ended with overlapping units: ' +
                            ($overlapDescriptions -join '; '))
                    }

                    $movedEnemyUnits = @($enemyGateFinalEntries |
                        Where-Object {
                            $friendlyUnits -notcontains $_.Unit -and
                                $enemyGateInitialPositions.ContainsKey(
                                    $_.Unit) -and
                                ($enemyGateInitialPositions[$_.Unit].X -ne
                                    $_.X -or
                                    $enemyGateInitialPositions[$_.Unit].Y -ne
                                    $_.Y)
                        } | ForEach-Object Unit | Sort-Object)
                    if ($movedEnemyUnits.Count -gt 0 -or
                            $enemyGateRoundsObserved -ge
                                $enemyGateMaximumRounds -or
                            (Get-Date) -ge $enemyGateDeadline) {
                        break
                    }

                    $enemyGateTrace = Get-RuntimeTraceText
                    $enemyGateSideEndBefore =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $enemyGateTrace `
                            -Pattern 'battle-side-round end '
                    $enemyGateRoundBefore =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $enemyGateTrace `
                            -Pattern 'battle-active-round enter' `
                            -Key 'battle-active-round'
                    if (-not (Invoke-PlaythroughEndFriendlyRound)) {
                        throw ('native end-of-round input did not start the ' +
                            'next enemy side')
                    }
                }
                if ($movedEnemyUnits.Count -eq 0 -and
                        -not $AllowStationaryEnemyRound) {
                    throw (('enemy round completed without any coordinate ' +
                        'change after {0} round(s); this gate did not exercise ' +
                        'movement collision. Use -AllowStationaryEnemyRound ' +
                        'only when the native checkpoint is known to wait.') -f
                        $enemyGateRoundsObserved)
                }

                # Completing the side round is not enough: the original
                # phase loop must re-enter the active round and hand control
                # back to at least one unspent friendly unit. This catches a
                # regression where AI phases run indefinitely and the player
                # never receives another turn.
                $returnToPlayerDeadline = (Get-Date).AddSeconds(10)
                $returnToPlayerReady = $false
                $returnToPlayerUnits = @()
                do {
                    $returnTrace = Get-RuntimeTraceText
                    $lastSideRoundEnd = $returnTrace.LastIndexOf(
                        'battle-side-round end ', [StringComparison]::Ordinal)
                    $lastActiveRoundReady = $returnTrace.LastIndexOf(
                        'battle-active-round ready', [StringComparison]::Ordinal)
                    if ($lastSideRoundEnd -ge 0 -and
                            $lastActiveRoundReady -gt $lastSideRoundEnd) {
                        $returnRoundAt = $returnTrace.LastIndexOf(
                            'battle-active-round enter',
                            [StringComparison]::Ordinal)
                        if ($returnRoundAt -ge 0) {
                            $returnRoundWindow =
                                $returnTrace.Substring($returnRoundAt)
                            $returnToPlayerUnits = @([regex]::Matches(
                                $returnRoundWindow,
                                '(?m)^battle-initial-candidate ' +
                                'unit=(?<unit>\d+) x=\d+ y=\d+ ' +
                                'selection_flags=(?<selection>\d+) ' +
                                'action_flags=(?<action>\d+)\r?$') |
                                Where-Object {
                                    ([int] $_.Groups['selection'].Value -band
                                        0x82) -eq 0 -and
                                    ([int] $_.Groups['action'].Value -band
                                        8) -eq 0
                                } | ForEach-Object {
                                    [int] $_.Groups['unit'].Value
                                } | Sort-Object -Unique)
                            if ($returnToPlayerUnits.Count -gt 0) {
                                $returnToPlayerReady = $true
                                break
                            }
                        }
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $returnToPlayerDeadline)
                if (-not $returnToPlayerReady) {
                    throw ('enemy round finished without returning player ' +
                        'control to an unspent friendly unit')
                }
                $nextPlayerUnit = [int] $returnToPlayerUnits[0]
                $nextPlayerAction = Start-PlaythroughUnitAction `
                    -Unit $nextPlayerUnit -X 0 -Y 0 -SkipRoundReadyWait
                if ($null -eq $nextPlayerAction) {
                    throw 'next player turn was interrupted before unit input'
                }
                if (-not $nextPlayerAction) {
                    throw ('next player turn did not accept input for ' +
                        'unit {0}' -f $nextPlayerUnit)
                }

                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'enemy-round-no-overlap'
                    loadSlotIndex = $LoadSlotIndex
                    friendlyUnits = @($friendlyUnits)
                    closedFriendlyActions = $enemyGateWaits
                    enemyRoundsObserved = $enemyGateRoundsObserved
                    enemyRoundSweep = [bool] $LoadedBattleEnemyRoundSweep
                    movedEnemyUnits = @($movedEnemyUnits)
                    enemyMovementObserved = $movedEnemyUnits.Count -gt 0
                    logicalUnitCount = $enemyGateFinalEntries.Count
                    overlapCount = $enemyGateOverlaps.Count
                    nextPlayerTurnReady = $returnToPlayerReady
                    nextPlayerTurnUnits = @($returnToPlayerUnits)
                    nextPlayerInputAccepted = [bool] $nextPlayerAction.Started
                    initialPositions = @($enemyGateInitialEntries |
                        Sort-Object Unit)
                    finalPositions = @($enemyGateFinalEntries |
                        Sort-Object Unit)
                    startedAtUtc = $enemyGateStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('loaded-battle enemy-round checkpoint: waits={0} ' +
                    'moved-enemies={1} units={2} overlaps=0') -f
                    $enemyGateWaits,
                    $(if ($movedEnemyUnits.Count -gt 0) {
                        $movedEnemyUnits -join ','
                    } else { 'none-native-stationary' }),
                    $enemyGateFinalEntries.Count)
            } elseif ($LoadedBattleReadyOnly) {
                $readyTrace = Get-RuntimeTraceText
                $readyWindows = Get-GameWindows
                $readyActiveUnits = @(Get-PlaythroughActiveUnits)
                $readyRoundCount = Get-CumulativeTraceMatchCount `
                    -TraceText $readyTrace `
                    -Pattern 'battle-active-round enter'
                $readyActionMenu = [bool] (
                    $readyWindows -match
                        'id=1287 class=Button .* visible=True')
                $readyMapUnits = (Get-CumulativeTraceMatchCount `
                    -TraceText $readyTrace -Pattern 'render-map-unit ' `
                    -Key 'render-map-unit') - $beforeLoadRenderUnits
                $readyMainWindow = [bool] ($readyWindows -match
                    'window=\d+ class=.* visible=True')
                if (-not $readyMainWindow -or $readyMapUnits -le 0) {
                    throw (('battle input gate requires a visible main ' +
                        'window with rendered map units; window={0} ' +
                        'map-units={1}') -f $readyMainWindow,
                        $readyMapUnits)
                }
                if ($readyActiveUnits.Count -eq 0 -and
                        -not $readyActionMenu) {
                    throw ('battle input signal did not identify a ' +
                        'player-controlled unit or action menu')
                }
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'player-controlled-input'
                    loadSlotIndex = $LoadSlotIndex
                    activeRoundCount = $readyRoundCount
                    advancedDialogueWaitCount = $readyDialogueWaitCount
                    activeUnits = @($readyActiveUnits)
                    actionMenuVisible = $readyActionMenu
                    mapUnitsRendered = $readyMapUnits
                    mainWindowVisible = $readyMainWindow
                    startedAtUtc = $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('loaded-battle ready checkpoint: ' +
                    'slot={0} rounds={1} active={2} menu={3}') -f
                    ($LoadSlotIndex + 1), $readyRoundCount,
                    ($readyActiveUnits -join ','), $readyActionMenu)
            } else {
            while ((Get-Date) -lt $playthroughDeadline) {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited before the first scenario completed'
                }
                if ($capturePlaythroughCheckpointPending) {
                    $playthroughCheckpointEvidence =
                        Save-PlaythroughBattleCheckpoint -SlotIndex 0
                    $playthroughCheckpointEvidence.Add(
                        'round', $playthroughRounds)
                    $playthroughCheckpointEvidence.Add(
                        'actions', $playthroughActions)
                    $capturePlaythroughCheckpointPending = $false
                    Write-Output (('playthrough checkpoint saved: round={0} ' +
                        'actions={1} native-directory={2}') -f
                        $playthroughRounds, $playthroughActions,
                        $playthroughCheckpointEvidence.nativeDirectory)
                    if ($CapturePlaythroughCheckpointOnly) { break }
                    $lastActiveRoundCount = Get-CumulativeTraceMatchCount `
                        -TraceText (Get-RuntimeTraceText) `
                        -Pattern 'battle-active-round enter'
                }
                $trace = Get-RuntimeTraceText
                # A terminal already present in the trace is authoritative even
                # if no bytes arrived during the latest poll. Evaluate it before
                # the stall watchdog so a quiet post-action frame cannot turn a
                # completed terminal into a false timeout.
                $terminalCount = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern $terminalPattern `
                    -Key 'battle-terminal'
                $terminalCandidate =
                    $terminalCount -gt $playthroughTerminalBaseline
                if ($terminalCandidate) {
                    $terminalTail = Get-RuntimeTraceTailText `
                        -MaximumLength 1048576
                    $terminalEvents = @(
                        Get-NativeBattleTerminalEvents `
                            -TraceText $terminalTail)
                    if ($terminalEvents.Count -eq 0) {
                        $terminalEvents = @(
                            Get-NativeBattleTerminalEvents `
                                -TraceText $trace)
                    }
                    if ($terminalEvents.Count -eq 0) {
                        throw ('battle terminal count advanced without a ' +
                            'parseable terminal event; count={0}' -f
                            $terminalCount)
                    }
                    $terminalEventEvidence =
                        $terminalEvents[$terminalEvents.Count - 1]
                    $playthroughTerminalState =
                        [int] $terminalEventEvidence.State
                    $playthroughTerminalEvidence =
                        $terminalEventEvidence.Value
                    break
                }
                # Native scenarios that resolve through post-encounter script
                # processing return state two rather than state five. Accept
                # only the complete phase-return -> process-begin -> return
                # sequence; the boot loop and early phase-return are not
                # terminal evidence.
                $postEncounterCount = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern $postEncounterPattern `
                    -Key 'battle-post-encounter'
                if ($postEncounterCount -gt
                        $playthroughPostEncounterBaseline) {
                    $postEncounterTail = Get-RuntimeTraceTailText `
                        -MaximumLength 1048576
                    $postEncounterCompletions = @(
                        Get-NativeBattlePostEncounterCompletions `
                            -TraceText $postEncounterTail)
                    if ($postEncounterCompletions.Count -eq 0) {
                        $postEncounterCompletions = @(
                            Get-NativeBattlePostEncounterCompletions `
                                -TraceText $trace)
                    }
                    # phase-return is published before process-begin and the
                    # final state-two return. Do not reject the gate during
                    # that legitimate intermediate interval; keep polling
                    # until the complete ordered sequence is observable.
                    if ($postEncounterCompletions.Count -gt 0) {
                        $postEncounterEvidence =
                            $postEncounterCompletions[
                                $postEncounterCompletions.Count - 1]
                        $playthroughTerminalState = 2
                        $playthroughTerminalEvidence =
                            $postEncounterEvidence.Value
                        $playthroughPostEncounterCompleted = $true
                        if ($ContinueCampaign -and
                                $campaignBattleIndex -lt
                                    [Math]::Max(0, $EvidenceScenarioIndex)) {
                            $campaignBattleIndex++
                            Write-Output (('campaign continuation: scenario {0} ' +
                                'finished; advancing toward scenario {1}') -f
                                ($campaignBattleIndex - 1), $EvidenceScenarioIndex)
                            $playthroughPostEncounterCompleted = $false
                            $playthroughTerminalState = $null
                            $playthroughTerminalEvidence = $null
                            $playthroughRounds = 0
                            $playthroughActions = 0
                            $playthroughAttacks = @()
                            $playthroughAttackAttempts = 0
                            $playthroughNativeMisses = 0
                            [void] $script:playthroughDefeatedEnemies.Clear()
                            $objectiveUnitSlots = @()
                            $objectiveUnitsExplicit = $false
                            $enemyUnits = @()
                            $script:playthroughFocusTargetUnit = -1
                            $script:playthroughActionMenuPending = $false
                            $script:playthroughRejectedDestinations = @{}
                            $script:playthroughUnavailableSelfCells = @{}
                            $script:playthroughNavigationVisitedCells = @{}
                            $script:playthroughPositionalVisitedCells =
                                New-Object 'System.Collections.Generic.Dictionary[string,int]'
                            $playthroughPendingActionTargets = @()
                            $campaignSortieSent = $false
                            $campaignEcConfirmed = $false
                            $traceNow = [string] (Get-RuntimeTraceText)
                            $playthroughTerminalBaseline =
                                Get-CumulativeTraceMatchCount -TraceText $traceNow `
                                    -Pattern $terminalPattern -Key 'battle-terminal'
                            $playthroughPostEncounterBaseline =
                                Get-CumulativeTraceMatchCount -TraceText $traceNow `
                                    -Pattern $postEncounterPattern -Key 'battle-post-encounter'
                            $lastPlaythroughTraceLength = -1
                            $playthroughTraceProgressAt = Get-Date
                            Start-Sleep -Milliseconds 300
                            continue
                        }
                        break
                    }
                }

                if ($trace.Length -ne $lastPlaythroughTraceLength) {
                    $lastPlaythroughTraceLength = $trace.Length
                    $playthroughTraceProgressAt = Get-Date
                } elseif (((Get-Date) -
                        $playthroughTraceProgressAt).TotalSeconds -ge
                        $PlaythroughStallTimeoutSeconds) {
                    $stallStatuses = Get-LatestUnitStatuses
                    $stallPositions = Get-LatestRenderedUnitPositions
                    $stallActiveUnits = @(Get-PlaythroughActiveUnits)
                    $stallWindows = Get-GameWindows
                    # Unit-information is normally dismissed before the next
                    # map action, but an animated round transition can open it
                    # after that guard and then stop publishing trace records.
                    # Treat the modal as the recoverable input-owner race it is
                    # instead of reporting a dead native battle.
                    if (Close-UnexpectedUnitInformationDialog `
                            -Windows $stallWindows) {
                        Write-Output ('playthrough closed an unexpected native ' +
                            'unit-information dialog during trace stall')
                        ++$playthroughActions
                        $playthroughTraceProgressAt = Get-Date
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    $stallWindowSummary = @(
                        [regex]::Matches(
                            $stallWindows,
                            '(?m)^window=\d+ class=[^ ]+ .*?visible=(?:True|False).*?client=\d+x\d+') |
                            ForEach-Object Value |
                            Select-Object -Last 8) -join '|'
                    $stallRenderedUnits = @($stallPositions.Keys |
                        Sort-Object) -join ','
                    $stallTransform = Get-LatestMapCursorTransform
                    $stallFirstEnemy = @($loadedSaveEnemyCells |
                        Select-Object -First 1)
                    $stallScrollSummary = if ($null -eq $stallTransform) {
                        'transform=missing'
                    } elseif ($stallFirstEnemy.Count -eq 0) {
                        'transform=present;loaded-enemy=missing'
                    } else {
                        $stallEnemyPoint = Convert-MapCellToClientPoint `
                            -X $stallFirstEnemy[0].X `
                            -Y $stallFirstEnemy[0].Y `
                            -Transform $stallTransform
                        ('transform={0},{1} viewport={2},{3},{4},{5}; ' +
                            'loaded-enemies={6}; first={7}@{8},{9}->{10},{11}') -f
                            $stallTransform.OriginX,
                            $stallTransform.OriginY,
                            $stallTransform.ViewportLeft,
                            $stallTransform.ViewportTop,
                            $stallTransform.ViewportWidth,
                            $stallTransform.ViewportHeight,
                            $loadedSaveEnemyCells.Count,
                            $stallFirstEnemy[0].Unit,
                            $stallFirstEnemy[0].X,
                            $stallFirstEnemy[0].Y,
                            $stallEnemyPoint.X,
                            $stallEnemyPoint.Y
                    }
                    $objectiveState = @($objectiveUnitSlots |
                        ForEach-Object {
                            $unit = [int] $_
                            $snapshot = $stallStatuses[$unit]
                            '{0}:{1}' -f $unit, $(if ($null -eq $snapshot) {
                                'missing'
                            } else {
                                'hp={0},status={1},flags={2}' -f
                                    $snapshot.Hp, $snapshot.Status,
                                    $snapshot.Flags
                            })
                        })
                    throw (('battle produced no native trace progress for ' +
                        '{0} seconds; attacks={1} actions={2} rounds={3} ' +
                        'terminal-matches={4} objectives={5}; active={6}; ' +
                        'rendered={7}; enemies={8}; alive={9}; stage={10}; ' +
                        'scroll={11}; windows={12}') -f
                        $PlaythroughStallTimeoutSeconds,
                        $playthroughAttacks.Count, $playthroughActions,
                        $playthroughRounds, $terminalCount,
                        ($objectiveState -join ';'),
                        ($stallActiveUnits -join ','),
                        $stallRenderedUnits,
                        ($enemyUnits -join ','),
                        $aliveEnemies.Count,
                        $playthroughLoopStage,
                        $stallScrollSummary,
                        $stallWindowSummary)
                }
                $activeRoundCount = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'battle-active-round enter'
                if ($activeRoundCount -gt $lastActiveRoundCount) {
                    $playthroughUnitMoved = $false
                    $lastActiveRoundCount = $activeRoundCount
                    $script:playthroughRejectedDestinations.Clear()
                    $script:playthroughRejectedDestinationRound =
                        $activeRoundCount
                }

                if ($CaptureEnemyMovementCheckpointOnly -and
                        $playthroughActions -gt 0 -and
                        $captureEnemyRoundsEnded -lt 8 -and
                        $lastActiveRoundCount -ne
                            $captureEnemyRoundEndedForActive) {
                    $captureWindows = Get-GameWindows
                    $captureTrace = Get-RuntimeTraceText
                    $captureDialogBegins = Get-CumulativeTraceMatchCount `
                        -TraceText $captureTrace `
                        -Pattern 'readable-dialog-box begin '
                    $captureDialogEnds = Get-CumulativeTraceMatchCount `
                        -TraceText $captureTrace `
                        -Pattern 'readable-dialog-box end '
                    if ($captureWindows -notmatch
                            'id=1287 class=Button .* visible=True' -and
                            $captureDialogBegins -le $captureDialogEnds -and
                            (Invoke-PlaythroughEndFriendlyRound)) {
                        $captureEnemyRoundEndedForActive =
                            $lastActiveRoundCount
                        ++$captureEnemyRoundsEnded
                        ++$playthroughActions
                        Write-Output ('enemy movement capture: ended ' +
                            'friendly round after the first action')
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                }
                $playthroughLoopStage = 'early-round'

                # A round-confirmation owner dialog can overlap a stale
                # hover-wait. Resolve visible native modals before treating
                # that hover as the next map interaction; otherwise posted
                # map clicks repeatedly hit the disabled parent window.
                $earlyWindows = Get-GameWindows
                if (Close-UnexpectedUnitInformationDialog `
                        -Windows $earlyWindows) {
                    Write-Output ('playthrough closed a concurrent native ' +
                        'unit-information dialog')
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $earlyRoundHandle =
                    Get-VisibleNativeDialogHandleForControl `
                        -Windows $earlyWindows -ControlId 1332
                if ($earlyRoundHandle -ne 0) {
                    $earlyRoundLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 6 `
                        -WindowHandle $earlyRoundHandle `
                        -Message 0x00F5 `
                        -Activate)
                    if (-not ($earlyRoundLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('early round confirmation failed: ' +
                            ($earlyRoundLines -join '; '))
                    }
                    Start-Sleep -Milliseconds 250
                    continue
                }

                # Scripted events can interrupt any quiet point in the battle
                # loop, including map redraws before active candidates are
                # published. An open native hover wait owns input; acknowledge
                # it before classifying candidate or rendered-unit state.
                # Use the ordering of the latest two records. Independent
                # cumulative counters can update in different polls while a
                # large trace is being appended, producing a false pending
                # wait even after the native complete record is present.
                $openHoverBegin = $trace.LastIndexOf(
                    'hover-wait phase=begin', [StringComparison]::Ordinal)
                $openHoverComplete = $trace.LastIndexOf(
                    'hover-wait phase=complete', [StringComparison]::Ordinal)
                if ($openHoverBegin -gt $openHoverComplete) {
                    $playthroughLoopStage = 'open-hover'
                    $dialoguePoint = Get-LatestStoryClickPoint
                    if ($null -eq $dialoguePoint) {
                        $dialoguePoint = [pscustomobject] @{
                            X = 0x140
                            Y = 0xDC
                        }
                    }
                    Invoke-PlaythroughDialogueClick `
                        -X $dialoguePoint.X -Y $dialoguePoint.Y `
                        -RequireHoverCompletion
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $playthroughDialogQuery = Get-LatestDialogActionQuery `
                    -TraceText $trace
                $playthroughQueryAt = $trace.LastIndexOf(
                    'dialog-action-query rows=', [StringComparison]::Ordinal)
                $playthroughSelectedAt = $trace.LastIndexOf(
                    'dialog-action-query selected=', [StringComparison]::Ordinal)
                if ($null -ne $playthroughDialogQuery -and
                        $playthroughDialogQuery.Rows -ge 1 -and
                        $playthroughDialogQuery.PanelX -ge 0 -and
                        $playthroughQueryAt -gt $playthroughSelectedAt) {
                    # Mid-battle scripted events can present the same drawn
                    # choice surface used by campaign story commands. Answer
                    # it through the native query path before classifying the
                    # round, otherwise the map input loop stalls behind the
                    # modal surface.
                    $storyTrace = $trace
                    $script:storyTrace = $trace
                    $slot10ChoiceIndex = 0
                    if ($env:CAOCAO_SLOT10_CHOICE_INDEX) {
                        $slot10ChoiceIndex =
                            [int] $env:CAOCAO_SLOT10_CHOICE_INDEX
                    }
                    Write-Output (('playthrough native dialog query: ' +
                        'rows={0} panel_x={1} row0={2}') -f
                        $playthroughDialogQuery.Rows,
                        $playthroughDialogQuery.PanelX,
                        $playthroughDialogQuery.Row0)
                    Invoke-DialogFirstChoice `
                        -Query $playthroughDialogQuery `
                        -ChoiceIndex $slot10ChoiceIndex
                    ++$playthroughActions
                    continue
                }
                $playthroughLoopStage = 'dialog-poll'

                $windows = Get-GameWindows
                if (Close-UnexpectedUnitInformationDialog -Windows $windows) {
                    Write-Output ('playthrough closed an unexpected native ' +
                        'unit-information dialog')
                    ++$playthroughActions
                    # Let the owning modal finish its native message loop
                    # before delivering the next map action. Closing and
                    # immediately re-entering unit action can race the 0x117
                    # dialog initialization at 5x speed.
                    Start-Sleep -Milliseconds 500
                    continue
                }
                $gameClient = Get-VisibleNativeGameClientSize `
                    -Windows $windows
                if ($null -eq $gameClient) {
                    Start-Sleep -Milliseconds 250
                    continue
                }
                # A completed action can leave the pending hint set after the
                # owner-drawn menu has already closed. Only a fresh window
                # snapshot may authorize another Wait command; otherwise the
                # driver can miss the menu and then spend its timeout looking
                # for an action end that happened before this poll.
                $playthroughActionMenuVisible = $windows -match
                    'id=1287 class=Button .* visible=True'
                if ($playthroughActionMenuVisible) {
                    $script:playthroughActionMenuPending = $true
                }
                $openReadableDialog = Get-OpenReadableDialogDescriptor
                $playthroughMessageDialogOpen =
                    $null -ne $openReadableDialog
                if ($playthroughMessageDialogOpen -and
                        [int] $openReadableDialog.Template -eq 0x00C1) {
                    # Resource 0x00C1 is the startup shell, not story text.
                    # Its appearance after battle input is the authoritative
                    # handoff from the native phase loop. Stop issuing centre
                    # clicks and let the normal terminal evidence path decode
                    # the preceding phase-return record.
                    $terminalTrace = [string] (Get-RuntimeTraceText)
                    $terminalEvents = @(
                        Get-NativeBattleTerminalEvents `
                            -TraceText $terminalTrace)
                    if ($terminalEvents.Count -gt 0) {
                        $terminalEventEvidence =
                            $terminalEvents[$terminalEvents.Count - 1]
                        $playthroughTerminalState =
                            [int] $terminalEventEvidence.State
                        $playthroughTerminalEvidence =
                            $terminalEventEvidence.Value
                    } else {
                        $playthroughTerminalState = 3
                        $playthroughTerminalEvidence =
                            'startup-dialog-after-battle'
                    }
                    Write-Output (('playthrough native terminal handoff: ' +
                        'state={0} event={1}') -f
                        $playthroughTerminalState,
                        $playthroughTerminalEvidence)
                    break
                }
                if ($playthroughMessageDialogOpen -and
                        $openReadableDialog.Template -eq 0x0152) {
                    Write-Output ('playthrough natural save dialog: ' +
                        'completing native resource 0x152')
                    [void] (Invoke-OpenNativeSaveDialog -SlotIndex 0)
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                if ($ContinueCampaign) {
                    # Campaign continuation: after the post-battle story the
                    # game returns to the pre-battle camp. Drive the native
                    # sortie button (leftmost of the four 50x50 status
                    # windows), confirm the roster dialog (control 0x56C) and
                    # answer drawn story choices.
                    if (-not $campaignEcConfirmed -and
                            -not $playthroughMessageDialogOpen) {
                        $campEcHandle =
                            Get-VisibleNativeDialogHandleForControl `
                                -Windows $windows -ControlId 0x56C
                        if ($campEcHandle -ne 0) {
                            $campEcLines = @(& $controlInvoker `
                                -ProcessId $gameProcessId `
                                -DesktopName $desktopName `
                                -WindowHandle $campEcHandle `
                                -ControlId 0 `
                                -Message 0x0111 `
                                -WParam 1 `
                                -LParam 0 `
                                -Post `
                                -Activate)
                            if ($campEcLines |
                                    Where-Object { $_ -eq 'sent' }) {
                                $campaignEcConfirmed = $true
                                Write-Output ('campaign continuation: ' +
                                    'confirmed native roster dialog')
                            }
                            Start-Sleep -Milliseconds 200
                            continue
                        }
                    }
                    if (-not $campaignSortieSent -and
                            -not $playthroughMessageDialogOpen -and
                            -not $playthroughActionMenuVisible) {
                        $campStatusWindows = @([regex]::Matches(
                            $windows,
                            '(?m)^\s+child=(?<handle>\d+) id=0 class=#32770 ' +
                                'title= visible=True rect=(?<left>\d+),' +
                                '(?<top>\d+),(?<right>\d+),(?<bottom>\d+) ') |
                            ForEach-Object {
                                $left = [int] $_.Groups['left'].Value
                                $top = [int] $_.Groups['top'].Value
                                $right = [int] $_.Groups['right'].Value
                                $bottom = [int] $_.Groups['bottom'].Value
                                if (($right - $left) -eq 50 -and
                                        ($bottom - $top) -eq 50) {
                                    [pscustomobject] @{
                                        Handle = [UInt64] $_.Groups[
                                            'handle'].Value
                                        Left = $left
                                    }
                                }
                            } | Sort-Object Left)
                        if ($campStatusWindows.Count -ge 4) {
                            $campSortieLines = @(& $controlInvoker `
                                -ProcessId $gameProcessId `
                                -DesktopName $desktopName `
                                -WindowHandle ([UInt64] $campStatusWindows[0].Handle) `
                                -ControlId 0 `
                                -Message 0x0111 `
                                -WParam 0x056B `
                                -LParam 0 `
                                -Post `
                                -Activate)
                            if ($campSortieLines |
                                    Where-Object { $_ -eq 'sent' }) {
                                $campaignSortieSent = $true
                                Write-Output ('campaign continuation: sent ' +
                                    'native camp sortie command')
                            }
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                    }
                    $campaignTrace = [string] (Get-RuntimeTraceText)
                    $campaignQuery = Get-LatestDialogActionQuery `
                        -TraceText $campaignTrace
                    $campaignQueryAt = $campaignTrace.LastIndexOf(
                        'dialog-action-query rows=',
                        [StringComparison]::Ordinal)
                    $campaignSelectedAt = $campaignTrace.LastIndexOf(
                        'dialog-action-query selected=',
                        [StringComparison]::Ordinal)
                    if ($null -ne $campaignQuery -and
                            $campaignQuery.Rows -ge 1 -and
                            $campaignQuery.PanelX -ge 0 -and
                            $campaignQueryAt -gt $campaignSelectedAt -and
                            -not $playthroughMessageDialogOpen) {
                        Write-Output (('campaign continuation: answering ' +
                            'drawn choice rows={0}') -f $campaignQuery.Rows)
                        $script:storyTrace = $campaignTrace
                        Invoke-DialogFirstChoice -Query $campaignQuery `
                            -ChoiceIndex 0
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                }
                $playthroughLoopStage = 'post-dialog'
                if ($playthroughMessageDialogOpen -and
                        -not $playthroughActionMenuVisible) {
                    if ($openReadableDialog.Template -eq 0x0117) {
                        # DialogBoxParamA records resource 0x117 before all of
                        # its child buttons are visible to desktop enumeration.
                        # Clicking map/story coordinates during this interval
                        # cancels the action, advances the phase, and makes the
                        # acceptance driver reopen the same unit action forever.
                        # Wait for the native controls that prove the menu is
                        # ready instead of treating this modal as story text.
                        $actionMenuDeadline = (Get-Date).AddSeconds(3)
                        do {
                            Start-Sleep -Milliseconds 50
                            $windows = Get-GameWindows
                            $playthroughActionMenuVisible = $windows -match
                                'id=1287 class=Button .* visible=True'
                        } while (-not $playthroughActionMenuVisible -and
                            (Get-Date) -lt $actionMenuDeadline)
                        if (-not $playthroughActionMenuVisible) {
                            throw ('native action-menu resource 0x117 did not ' +
                                'publish control 1287 within three seconds')
                        }
                    } else {
                        # A defeated unit can publish a post-hit message after
                        # the action-end/candidate checkpoint has already
                        # resumed. The message is modal even though the map
                        # windows are still alive; sending map input here
                        # blocks until the harness times out, so acknowledge
                        # the dialog first.
                        $dialoguePoint = Get-LatestStoryClickPoint
                        if ($null -eq $dialoguePoint) {
                            $dialoguePoint = [pscustomobject] @{
                                X = 0x140
                                Y = 0xDC
                            }
                        }
                        Invoke-PlaythroughDialogueClick `
                            -X $dialoguePoint.X -Y $dialoguePoint.Y
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                }
                if ($CaptureVictoryEdgeCheckpointOnly -and
                        $victoryEdgeCheckpointPending -and
                        -not $victoryEdgeCheckpointCaptured) {
                    if ($playthroughActionMenuVisible) {
                        if (-not (Invoke-PlaythroughWaitAction)) {
                            throw ('victory-edge checkpoint could not close ' +
                                'the native action menu with wait')
                        }
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    $captureBlockingDialog =
                        $playthroughMessageDialogOpen -or
                        $windows -match
                            'window=\d+ class=#32770 .* visible=True'
                    if (-not $captureBlockingDialog) {
                        $stableTrace = [string] $trace
                        $lastRestoreBegin = $stableTrace.LastIndexOf(
                            'action-restore begin text=',
                            [StringComparison]::Ordinal)
                        $lastRestoreEnd = $stableTrace.LastIndexOf(
                            'action-restore end action=',
                            [StringComparison]::Ordinal)
                        $lastHoverBegin = $stableTrace.LastIndexOf(
                            'hover-wait phase=begin',
                            [StringComparison]::Ordinal)
                        $lastHoverComplete = $stableTrace.LastIndexOf(
                            'hover-wait phase=complete',
                            [StringComparison]::Ordinal)
                        $lastUnitActionEnd = $stableTrace.LastIndexOf(
                            'battle-unit-action end unit=',
                            [StringComparison]::Ordinal)
                        $lastInitialCandidate = $stableTrace.LastIndexOf(
                            'battle-initial-candidate unit=',
                            [StringComparison]::Ordinal)
                        $lastActiveCandidate = $stableTrace.LastIndexOf(
                            'battle-active-candidate unit=',
                            [StringComparison]::Ordinal)
                        $lastInputCandidate = [Math]::Max(
                            $lastInitialCandidate, $lastActiveCandidate)
                        $checkpointWaitsSettled =
                            $lastRestoreBegin -le $lastRestoreEnd -and
                            $lastHoverBegin -le $lastHoverComplete
                        $checkpointInputRestored =
                            $lastInputCandidate -gt $lastUnitActionEnd -or
                            ($lastUnitActionEnd -ge 0 -and
                                $lastRestoreEnd -gt $lastUnitActionEnd -and
                                $lastHoverComplete -gt $lastUnitActionEnd)
                        $checkpointDiagnostic = ('menu={0} blocking={1} ' +
                            'waits={2} restored={3} candidate={4} ' +
                            'action-end={5}') -f
                            [bool] $playthroughActionMenuVisible,
                            [bool] $captureBlockingDialog,
                            [bool] $checkpointWaitsSettled,
                            [bool] $checkpointInputRestored,
                            $lastInputCandidate, $lastUnitActionEnd
                        if ($checkpointDiagnostic -ne
                                $victoryEdgeCheckpointDiagnostic) {
                            $victoryEdgeCheckpointDiagnostic =
                                $checkpointDiagnostic
                            Write-Output (('victory-edge checkpoint wait: ' +
                                '{0}') -f $checkpointDiagnostic)
                        }
                        if ($checkpointWaitsSettled -and
                                $checkpointInputRestored) {
                            if ($null -eq $victoryEdgeStableSince) {
                                $victoryEdgeStableSince = Get-Date
                                Start-Sleep -Milliseconds 150
                                continue
                            }
                            if (((Get-Date) -
                                    $victoryEdgeStableSince).TotalMilliseconds -lt 300) {
                                Start-Sleep -Milliseconds 100
                                continue
                            }
                            $victoryEdgeSnapshots = Get-LatestUnitStatuses
                            $victoryEdgeDefeated = @($objectiveUnitSlots |
                                Where-Object {
                                    $objectiveUnit = [int] $_
                                    $snapshot = $victoryEdgeSnapshots[$objectiveUnit]
                                    $script:playthroughDefeatedEnemies.Contains(
                                        $objectiveUnit) -or
                                        ($null -ne $snapshot -and
                                            $snapshot.Hp -le 0)
                                })
                            $victoryEdgeRemaining = @($objectiveUnitSlots |
                                Where-Object {
                                    $victoryEdgeDefeated -notcontains [int] $_
                                })
                            if ($victoryEdgeDefeated.Count -gt 0 -and
                                    $victoryEdgeRemaining.Count -gt 0) {
                                $progressFingerprint =
                                    Get-VictoryEdgeGameplayProgressFingerprint `
                                        -TraceText $stableTrace
                                $checkpointNeedsSave =
                                    $victoryEdgeCheckpointSaveCount -eq 0 -or
                                    $progressFingerprint -ne
                                        $victoryEdgeCheckpointSavedProgress
                                if ($checkpointNeedsSave) {
                                    if ($victoryEdgeCheckpointSaveCount -ge 4) {
                                        throw ('victory-edge checkpoint state did ' +
                                            'not settle after four saves; later ' +
                                            'saves kept replaying gameplay events')
                                    }
                                    $victoryEdgeCheckpointEvidence =
                                        Save-PlaythroughBattleCheckpoint -SlotIndex 0
                                    ++$victoryEdgeCheckpointSaveCount
                                    $victoryEdgeCheckpointSavedProgress =
                                        Get-VictoryEdgeGameplayProgressFingerprint `
                                            -TraceText ([string] (Get-RuntimeTraceText))
                                    $victoryEdgeCheckpointSavedAt = Get-Date
                                    $victoryEdgeStableSince = $null
                                    Write-Output (('victory-edge checkpoint: ' +
                                        'saved settled state attempt={0}') -f
                                        $victoryEdgeCheckpointSaveCount)
                                    continue
                                }
                                if ($null -eq $victoryEdgeCheckpointSavedAt -or
                                        ((Get-Date) -
                                            $victoryEdgeCheckpointSavedAt).
                                            TotalMilliseconds -lt 2000) {
                                    Start-Sleep -Milliseconds 100
                                    continue
                                }
                                $victoryEdgeCheckpointEvidence.Add(
                                    'remainingObjectiveUnits',
                                    $victoryEdgeRemaining)
                                $victoryEdgeCheckpointEvidence.Add(
                                    'defeatedObjectiveUnits',
                                    $victoryEdgeDefeated)
                                $victoryEdgeCheckpointEvidence.Add(
                                    'settleSaveCount',
                                    $victoryEdgeCheckpointSaveCount)
                                $victoryEdgeCheckpointEvidence.Add(
                                    'postSaveQuietMilliseconds', 2000)
                                $victoryEdgeCheckpointEvidence.Add(
                                    'gameplayProgressStable', $true)
                                $victoryEdgeCheckpointCaptured = $true
                                $remainingObjectiveText =
                                    $victoryEdgeRemaining -join ','
                                $defeatedObjectiveText =
                                    $victoryEdgeDefeated -join ','
                                Write-Output (('victory-edge checkpoint: ' +
                                    'remaining={0} defeated={1} native-directory={2}') -f
                                    $remainingObjectiveText, $defeatedObjectiveText,
                                    $victoryEdgeCheckpointEvidence.nativeDirectory)
                                break
                            }
                        }
                        $victoryEdgeStableSince = $null
                        Start-Sleep -Milliseconds 100
                        continue
                    }
                }
                # Resource 0x117 is the unit action menu (cancel/attack/
                # strategy/item/wait). It is not a unit-detail dialog. When its
                # native Cancel control is already visible, map it directly to
                # the action-menu branch below; classifying it as a detail
                # dialog would click Cancel and manufacture the exact reopen
                # loop this acceptance test is meant to detect.
                $detailHandle = if ($playthroughActionMenuVisible) {
                    [UInt64] 0
                } else {
                    Get-VisibleNativeDialogHandleForControl `
                        -Windows $windows -ControlId 1027
                }
                $detailOpenCount = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'UD-(?:OPEN|FULL)'
                if ($detailOpenCount -le $lastDetailOpenCount) {
                    # The unit-detail window is pre-created and can exist in
                    # the window tree while hidden or while another modal is
                    # active. Only a fresh recovered initialize call proves it
                    # is the current interactive dialog.
                    $detailHandle = [UInt64] 0
                }
                if ($detailHandle -ne 0) {
                    # The final story interaction can leave the native unit
                    # detail dialog above an already-created action menu.
                    # Map/action clicks cannot reach the battle beneath that
                    # modal. Confirmation must be sent through its actual
                    # Win32 button before the playthrough inspects the menu.
                    ++$playthroughDetailConfirmations
                    $lastDetailOpenCount = $detailOpenCount
                    if ($playthroughDetailConfirmations -gt 12) {
                        throw ('playthrough unit detail reopened {0} times; ' +
                            'the parent native action state is not advancing' -f
                            $playthroughDetailConfirmations)
                    }
                    Write-Output 'playthrough unit detail appeared: confirming'
                    $detailLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 2 `
                        -WindowMatchControlId 1027 `
                        -WindowHandle $detailHandle `
                        -Message 0x00F5 `
                        -Activate)
                    if (-not ($detailLines | Where-Object { $_ -eq 'sent' })) {
                        throw ('playthrough unit detail confirmation failed: ' +
                            ($detailLines -join '; '))
                    }
                    $detailDeadline = (Get-Date).AddSeconds(10)
                    do {
                        Start-Sleep -Milliseconds 100
                        $detailWindows = Get-GameWindows
                        $detailHandleAfterConfirm =
                            Get-VisibleNativeDialogHandleForControl `
                                -Windows $detailWindows -ControlId 1027
                        if ($detailHandleAfterConfirm -eq 0) {
                            break
                        }
                    } while ((Get-Date) -lt $detailDeadline)
                    $detailHandleAfterConfirm =
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $detailWindows -ControlId 1027
                    if ($detailHandleAfterConfirm -ne 0) {
                        $closeLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 0 `
                            -WindowMatchControlId 1027 `
                            -WindowHandle $detailHandleAfterConfirm `
                            -Message 0x0010 `
                            -Activate)
                        if (-not ($closeLines | Where-Object { $_ -eq 'sent' })) {
                            throw ('playthrough unit detail close failed: ' +
                                ($closeLines -join '; '))
                        }
                        $detailDeadline = (Get-Date).AddSeconds(5)
                        do {
                            Start-Sleep -Milliseconds 100
                            $detailWindows = Get-GameWindows
                            $detailHandleAfterClose =
                                Get-VisibleNativeDialogHandleForControl `
                                    -Windows $detailWindows -ControlId 1027
                            if ($detailHandleAfterClose -eq 0) {
                                break
                            }
                        } while ((Get-Date) -lt $detailDeadline)
                    }
                    $detailHandleAfterClose =
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $detailWindows -ControlId 1027
                    if ($detailHandleAfterClose -ne 0) {
                        throw 'playthrough unit detail did not close'
                    }
                    Start-Sleep -Milliseconds 250
                    $afterDetailWindows = Get-GameWindows
                    if ($afterDetailWindows -match
                            'id=1287 class=Button .* visible=True' -and
                            (Invoke-PlaythroughCancelAction)) {
                        Write-Output ('playthrough parent action menu ' +
                            'cancelled after unit detail')
                    }
                    continue
                }
                if ($playthroughActionMenuVisible) {
                    $playthroughLoopStage = 'action-menu'
                    # A native phase cycle remains open while it waits for the
                    # player's unit command. Resolve this modal before the
                    # generic cycle fallback sends clicks to the map.
                    $menuPositions = Get-LatestRenderedUnitPositions
                    $menuTransform = Get-LatestMapCursorTransform
                    $menuLiveUnits = @(Get-LiveBattleUnitRoster)
                    if ($null -ne $menuTransform -and
                            $menuLiveUnits.Count -gt 0) {
                        $menuPositions = @{}
                        foreach ($menuUnit in $menuLiveUnits) {
                            $menuPositions[[int] $menuUnit.Unit] =
                                Convert-MapCellToClientPoint `
                                    -X ([int] $menuUnit.X) `
                                    -Y ([int] $menuUnit.Y) `
                                    -Transform $menuTransform
                        }
                    }
                    foreach ($objectiveUnit in $objectiveUnitSlots) {
                        if ($script:playthroughDefeatedEnemies.Contains(
                                [int] $objectiveUnit)) {
                            continue
                        }
                        if ($menuPositions.ContainsKey($objectiveUnit)) {
                            $objectiveLastRenderedPositions[$objectiveUnit] =
                                $menuPositions[$objectiveUnit]
                        } elseif ($objectiveLastRenderedPositions.ContainsKey(
                                $objectiveUnit)) {
                            $menuPositions[$objectiveUnit] =
                                $objectiveLastRenderedPositions[$objectiveUnit]
                        }
                    }
                    $aliveMenuEnemies = @($enemyUnits | Where-Object {
                        -not $script:playthroughDefeatedEnemies.Contains([int] $_) -and
                            $menuPositions.ContainsKey($_)
                    })
                    # Objective units determine the route, not whether an
                    # immediately adjacent enemy may be attacked. Restricting
                    # every action menu to a distant objective made the driver
                    # spend whole rounds walking past valid targets and then
                    # hit the native twenty-round limit. Invoke-Playthrough-
                    # AttackAction still receives ObjectiveUnits as its target
                    # ordering, but every live adjacent target is eligible.
                    $attackTargetPool = $aliveMenuEnemies
                    $menuLiveUnitsBySlot = @{}
                    foreach ($menuLiveUnit in $menuLiveUnits) {
                        $menuLiveUnitsBySlot[[int] $menuLiveUnit.Unit] =
                            $menuLiveUnit
                    }
                    # The selector has already accepted the destination before
                    # 0x117 opens. Sprite frames can still show the actor's
                    # pre-move cell, so derive adjacency from the same live
                    # records the native selector used. Objective units affect
                    # priority inside Invoke-PlaythroughAttackAction, not
                    # whether a different adjacent enemy is a legal action.
                    $unitPosition = $menuPositions[$unit]
                    $menuActorCellX = $null
                    $menuActorCellY = $null
                    if ($menuLiveUnitsBySlot.ContainsKey([int] $unit)) {
                        $menuActor = $menuLiveUnitsBySlot[[int] $unit]
                        $menuActorCellX = [int] $menuActor.X
                        $menuActorCellY = [int] $menuActor.Y
                    }
                    # The 0x117 window can appear before the actor's live
                    # record commits a just-selected destination. In that
                    # window the target-selection cursor is authoritative.
                    # Without this override, a unit that moved adjacent to an
                    # enemy was evaluated at its old cell, found no adjacent
                    # target, and consumed the action with Wait.
                    $menuTraceTail = [string] (Get-RuntimeTraceTailText `
                        -MaximumLength 1048576)
                    $menuBeginPattern = ('(?m)^battle-unit-action begin ' +
                        'unit={0}\r?$') -f [int] $unit
                    $menuBeginMatches = [regex]::Matches(
                        $menuTraceTail, $menuBeginPattern)
                    if ($menuBeginMatches.Count -gt 0) {
                        $menuCurrentTrace = $menuTraceTail.Substring(
                            $menuBeginMatches[
                                $menuBeginMatches.Count - 1].Index)
                        $menuCellMatches = [regex]::Matches(
                            $menuCurrentTrace,
                            ('action-target-cursor=(?<x>\d+),(?<y>\d+) ' +
                                'available='))
                        if ($menuCellMatches.Count -gt 0) {
                            $menuSelectedCell = $menuCellMatches[
                                $menuCellMatches.Count - 1]
                            $menuActorCellX = [int] $menuSelectedCell.Groups[
                                'x'].Value
                            $menuActorCellY = [int] $menuSelectedCell.Groups[
                                'y'].Value
                            $menuSelectedTransform =
                                Get-LatestMapCursorTransform
                            if ($null -ne $menuSelectedTransform) {
                                $unitPosition = Convert-MapCellToClientPoint `
                                    -X $menuActorCellX `
                                    -Y $menuActorCellY `
                                    -Transform $menuSelectedTransform
                            }
                        }
                    }
                    $adjacentEnemies = if ($null -ne $menuActorCellX -and
                            $menuLiveUnitsBySlot.ContainsKey([int] $unit)) {
                        @($attackTargetPool | Where-Object {
                            $targetUnit = [int] $_
                            if (-not $menuLiveUnitsBySlot.ContainsKey(
                                    $targetUnit)) {
                                return $false
                            }
                            # Status one is also used by live reinforcement
                            # records once they enter the battlefield. The
                            # live coordinate table and native selector are
                            # authoritative for attack eligibility; filtering
                            # status one made adjacent 71/80/82/83 targets
                            # look absent and consumed the unit action as Wait.
                            $targetPosition =
                                $menuLiveUnitsBySlot[$targetUnit]
                            ([Math]::Abs(
                                $targetPosition.X - $menuActorCellX) +
                                [Math]::Abs(
                                    $targetPosition.Y - $menuActorCellY)) -le 1
                        })
                    } else {
                        @()
                    }
                    if ($adjacentEnemies.Count -eq 0 -and
                            $null -ne $menuActorCellX -and
                            $playthroughPendingActionTargets.Count -gt 0) {
                        $adjacentEnemies = @(
                            $playthroughPendingActionTargets | Where-Object {
                                $pendingTarget = [int] $_
                                if ($script:playthroughDefeatedEnemies.
                                        Contains($pendingTarget) -or
                                        -not $menuLiveUnitsBySlot.
                                            ContainsKey($pendingTarget) -or
                                        $menuLiveUnitsBySlot[
                                            $pendingTarget].Side -ne 'enemy') {
                                    return $false
                                }
                                $pendingTargetPosition =
                                    $menuLiveUnitsBySlot[$pendingTarget]
                                ([Math]::Abs(
                                    $pendingTargetPosition.X -
                                        $menuActorCellX) +
                                    [Math]::Abs(
                                        $pendingTargetPosition.Y -
                                            $menuActorCellY)) -le 1
                            })
                    }
                    if (-not $ExerciseLoadedBattle -and
                            -not $playthroughUnitMoved) {
                        # No playthrough move has completed yet. This menu is
                        # the residual same-cell menu left by the final story
                        # click; map input is disabled while it is open. Close
                        # it through the native Cancel control, then perform a
                        # real hover-to-unit and click-destination movement.
                        if (Invoke-PlaythroughCancelAction) {
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                            Start-Sleep -Milliseconds 300
                            continue
                        }
                        throw 'playthrough could not close the residual unit action menu'
                    }
                    if ($CaptureVictoryEdgeCheckpointOnly -and
                            $victoryEdgeCheckpointPending -and
                            -not $victoryEdgeCheckpointCaptured) {
                        # Do not risk defeating the final objective before a
                        # replay-stable checkpoint is saved. Spend the remainder
                        # of this player phase with native Wait commands.
                        if (-not (Invoke-PlaythroughWaitAction)) {
                            throw ('victory-edge checkpoint wait action did not ' +
                                'close the native menu')
                        }
                        $playthroughPendingActionTargets = @()
                        $script:playthroughActionMenuPending = $false
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if ($adjacentObjectiveEnabled -and
                            $adjacentObjectiveReached -and
                            $unit -eq $AdjacentObjectiveActorUnit) {
                        if (-not (Invoke-PlaythroughWaitAction)) {
                            throw ('adjacent objective actor could not finish ' +
                                'its native action menu with Wait')
                        }
                        $playthroughPendingActionTargets = @()
                        $script:playthroughActionMenuPending = $false
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    # See the equivalent decision in the later action-menu
                    # branch: after a real advance toward Liu Shan, do not
                    # let an ordinary adjacent reinforcement pin the unit in
                    # a rear-guard fight. A zero-movement turn may still
                    # attack normally.
                    $terminalEnemyAdjacent = @($adjacentEnemies |
                        Where-Object {
                            $objectiveUnitSlots -contains [int] $_
                        }).Count -gt 0
                    $skipOrdinaryAttack = $ExerciseLoadedBattle -and
                        $victoryTarget -eq '刘禅' -and
                        $objectiveUnitSlots.Count -eq 1 -and
                        [int] $objectiveUnitSlots[0] -eq 35 -and
                        $script:playthroughRealDisplacement -and
                        -not $terminalEnemyAdjacent
                    if ($adjacentEnemies.Count -gt 0) {
                        Write-Output (('playthrough action policy: unit={0} ' +
                            'real-move={1} adjacent={2} terminal={3} ' +
                            'skip-ordinary={4}') -f $unit,
                            $script:playthroughRealDisplacement,
                            ($adjacentEnemies -join ','),
                            $terminalEnemyAdjacent, $skipOrdinaryAttack)
                    }
                    if ($adjacentEnemies.Count -gt 0 -and
                            -not $skipOrdinaryAttack) {
                        if ($CaptureLoadedAttackCheckpoint) {
                            $loadedAttackCheckpointEvidence =
                                Save-PlaythroughBattleCheckpoint -SlotIndex 0
                            $loadedAttackCheckpointCaptured = $true
                            break
                        }
                        $attack = Get-PlaythroughAttackResult -Output @(
                            Invoke-PlaythroughAttackAction `
                                -Unit $unit `
                                -UnitX $unitPosition.X `
                                -UnitY $unitPosition.Y `
                                -PriorityUnits $objectiveUnitSlots `
                                -TerminalObjectiveUnits $objectiveUnitSlots `
                                -AllowNativeMiss)
                        if ($null -eq $attack) {
                            if ((Get-GameWindows) -match
                                    'id=1287 class=Button .* visible=True') {
                                if (-not (Invoke-PlaythroughWaitAction)) {
                                    throw ('playthrough wait action did not close ' +
                                        'the menu after an unavailable target')
                                }
                            }
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                        } else {
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                            ++$playthroughAttackAttempts
                            if ($attack.Missed) {
                                ++$playthroughNativeMisses
                                Write-Output (('playthrough native miss: ' +
                                    'attacker={0} target={1} HP={2}; ' +
                                    'attempts={3} misses={4}') -f
                                    $attack.Attacker, $attack.Target,
                                    $attack.After, $playthroughAttackAttempts,
                                    $playthroughNativeMisses)
                            } else {
                                $playthroughAttacks += $attack
                                if ($attack.After -eq 0) {
                                    [void] $script:playthroughDefeatedEnemies.Add(
                                        [int] $attack.Target)
                                    if (Save-VictoryEdgeCheckpointForAttack `
                                            -Attack $attack) {
                                        break
                                    }
                                } elseif (Save-VictoryEdgeCheckpointForAttack `
                                        -Attack $attack) {
                                    break
                                }
                                Write-Output (('playthrough attack: ' +
                                    'target={0} HP={1}->{2} ' +
                                    'total-attacks={3} attempts={4} misses={5}') -f
                                    $attack.Target, $attack.Before,
                                    $attack.After, $playthroughAttacks.Count,
                                    $playthroughAttackAttempts,
                                    $playthroughNativeMisses)
                                if ($attack.TerminalHandoffStarted) {
                                    $terminalTrace = [string] (
                                        Get-RuntimeTraceText)
                                    $terminalEvents = @(
                                        Get-NativeBattleTerminalEvents `
                                            -TraceText $terminalTrace)
                                    if ($terminalEvents.Count -gt 0) {
                                        $terminalEventEvidence =
                                            $terminalEvents[
                                                $terminalEvents.Count - 1]
                                        $playthroughTerminalState =
                                            [int] $terminalEventEvidence.State
                                        $playthroughTerminalEvidence =
                                            $terminalEventEvidence.Value
                                    }
                                    break
                                }
                                if ($LoadedBattleAttackOnly) { break }
                            }
                        }
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 500
                        continue
                    }
                    if (-not (Invoke-PlaythroughWaitAction)) {
                        throw 'playthrough wait action did not close the native menu'
                    }
                    $playthroughPendingActionTargets = @()
                    $script:playthroughActionMenuPending = $false
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 500
                    continue
                }
                $playthroughLoopStage = 'transition'
                $transitionBegins = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-round-transition begin'
                $transitionEnds = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-round-transition end result='
                if ($transitionBegins -gt $transitionEnds) {
                    $transitionWindows = Get-GameWindows
                    $roundConfirmationHandle =
                        Get-VisibleNativeDialogHandleForControl `
                            -Windows $transitionWindows -ControlId 1332
                    if ($roundConfirmationHandle -ne 0) {
                        # The round-end prompt is a modal dialog. Map clicks sent
                        # to the disabled game window cannot acknowledge it.
                        $roundConfirmationLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 6 `
                            -WindowHandle $roundConfirmationHandle `
                            -Message 0x00F5 `
                            -Activate)
                        if (-not ($roundConfirmationLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('round confirmation failed: ' +
                                ($roundConfirmationLines -join '; '))
                        }
                        Start-Sleep -Milliseconds 500
                        continue
                    }
                    Invoke-StoryMouseClick
                    Start-Sleep -Milliseconds 500
                    continue
                }

                $playthroughLoopStage = 'hover-check'
                $hoverBegins = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'hover-wait phase=begin'
                $hoverCompletes = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'hover-wait phase=complete'
                if ($hoverBegins -gt $hoverCompletes -and
                        @((Get-PlaythroughActiveUnits)).Count -eq 0) {
                    # Post-round and post-detail scripts use the same native
                    # hover-wait ABI as dialogue. With no active friendly unit,
                    # the blocking wait is a script acknowledgement rather
                    # than map movement selection.
                    Invoke-StoryMouseClick
                    Start-Sleep -Milliseconds 250
                    continue
                }

                $playthroughLoopStage = 'cycle-check'
                $cycleBegins = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-phase-cycle begin caller='
                $cycleEnds = Get-CumulativeTraceMatchCount `
                    -TraceText $trace `
                    -Pattern 'battle-phase-cycle end caller='
                $activeEnters = Get-CumulativeTraceMatchCount `
                    -TraceText $trace -Pattern 'battle-active-round enter'
                $lastSide = $trace.LastIndexOf(
                    'battle-side-round phase=', [StringComparison]::Ordinal)
                $lastActive = $trace.LastIndexOf(
                    'battle-active-round enter', [StringComparison]::Ordinal)
                $lastCycleBegin = $trace.LastIndexOf(
                    'battle-phase-cycle begin caller=',
                    [StringComparison]::Ordinal)
                if ($CaptureEnemyMovementCheckpoint -and
                        -not $enemyMovementCheckpointCaptured -and
                        $cycleBegins -le $cycleEnds) {
                    $enemyBeginEntries =
                        @(Get-LatestBattleSideUnitSnapshot -Boundary begin)
                    $enemyEndEntries =
                        @(Get-LatestBattleSideUnitSnapshot -Boundary end)
                    if ($enemyBeginEntries.Count -gt 0 -and
                            $enemyEndEntries.Count -gt 0) {
                        $enemyBeginPositions = @{}
                        foreach ($entry in $enemyBeginEntries) {
                            $enemyBeginPositions[$entry.Unit] = $entry
                        }
                        $movedEnemyUnits = @($enemyEndEntries |
                            Where-Object {
                                $enemyBeginPositions.ContainsKey($_.Unit) -and
                                    ($enemyBeginPositions[$_.Unit].X -ne
                                        $_.X -or
                                        $enemyBeginPositions[$_.Unit].Y -ne
                                        $_.Y)
                            } | ForEach-Object Unit | Sort-Object)
                        if ($movedEnemyUnits.Count -gt 0) {
                            $enemyMovementCheckpointEvidence =
                                Save-PlaythroughBattleCheckpoint -SlotIndex 0
                            $enemyMovementCheckpointEvidence.Add(
                                'movedEnemyUnits', @($movedEnemyUnits))
                            $enemyMovementCheckpointCaptured = $true
                            Write-Output (('enemy movement checkpoint: ' +
                                'moved={0} native-directory={1}') -f
                                ($movedEnemyUnits -join ','),
                                $enemyMovementCheckpointEvidence.nativeDirectory)
                            if ($CaptureEnemyMovementCheckpointOnly) {
                                break
                            }
                        }
                    }
                }
                if ($cycleBegins -gt $cycleEnds -and
                        $lastCycleBegin -gt $lastActive) {
                    ++$playthroughRounds
                    if ($CapturePlaythroughCheckpointAtRound -gt 0 -and
                            -not $capturePlaythroughCheckpointPending -and
                            $playthroughRounds -ge
                                $CapturePlaythroughCheckpointAtRound) {
                        $capturePlaythroughCheckpointPending = $true
                    }
                    Start-Sleep -Milliseconds 250
                    continue
                }
                if ($lastSide -gt $lastActive) {
                    Start-Sleep -Milliseconds 250
                    continue
                }

                $playthroughLoopStage = 'positions'
                $positions = Get-LatestRenderedUnitPositions
                # Rendering is viewport-culled, while battle actions use the
                # complete native 0x73-record table. Keep rendered sprites as
                # the animation-completion signal, then fill any off-screen
                # logical positions from the live unit records.
                $liveTransform = Get-LatestMapCursorTransform
                $liveBattleUnits = @(Get-LiveBattleUnitRoster)
                $newLiveEnemies = @($liveBattleUnits | Where-Object {
                    $_.Side -eq 'enemy' -and
                        $enemyUnits -notcontains [int] $_.Unit
                })
                if ($newLiveEnemies.Count -gt 0) {
                    $enemyUnits = @(@($enemyUnits) + @($newLiveEnemies |
                        ForEach-Object { [int] $_.Unit }) |
                        Sort-Object -Unique)
                    $loadedSaveEnemyCells = @(@($loadedSaveEnemyCells) +
                        @($newLiveEnemies) | Sort-Object Unit -Unique)
                    if (-not $objectiveUnitsExplicit -and
                            ($ExerciseLoadedBattle -or
                                $ExercisePlaythrough)) {
                        # Late-stage reinforcements are ordinary enemy units,
                        # not a new acceptance scope. Include every enemy once
                        # the native table makes it live so terminal proof
                        # cannot stop after only the initially visible wave.
                        $objectiveUnitSlots = @(@($objectiveUnitSlots) +
                            @($newLiveEnemies |
                                ForEach-Object { [int] $_.Unit }) |
                            Sort-Object -Unique)
                    }
                    Write-Output (('playthrough enemy roster expanded: {0}') -f
                        (($newLiveEnemies | ForEach-Object { [int] $_.Unit }) `
                            -join ','))
                }
                if ($adjacentObjectiveEnabled) {
                    $adjacentActorLive = @($liveBattleUnits | Where-Object {
                        [int] $_.Unit -eq $AdjacentObjectiveActorUnit
                    }) | Select-Object -First 1
                    $adjacentTargetLive = @($liveBattleUnits | Where-Object {
                        [int] $_.Unit -eq $AdjacentObjectiveTargetUnit
                    }) | Select-Object -First 1
                    if ($null -ne $adjacentActorLive -and
                            $null -ne $adjacentTargetLive -and
                            ([Math]::Abs($adjacentActorLive.X -
                                    $adjacentTargetLive.X) +
                                [Math]::Abs($adjacentActorLive.Y -
                                    $adjacentTargetLive.Y)) -le 1 -and
                            -not $adjacentObjectiveReached) {
                        $adjacentObjectiveReached = $true
                        $script:playthroughPositionalVisitedCells.Clear()
                        Write-Output (('adjacent objective reached: actor={0} ' +
                            'target={1} actor-cell={2},{3} target-cell={4},{5}') -f
                            $AdjacentObjectiveActorUnit,
                            $AdjacentObjectiveTargetUnit,
                            $adjacentActorLive.X, $adjacentActorLive.Y,
                            $adjacentTargetLive.X, $adjacentTargetLive.Y)
                    }
                }
                if ($null -ne $liveTransform) {
                    foreach ($liveUnit in $liveBattleUnits) {
                        # The rendered table is viewport-culled and retains a
                        # unit's last on-screen sprite after it moves away.
                        # Treating that stale point as live made an off-screen
                        # target look as though it occupied every chasing
                        # actor's current cell. Live records transformed by the
                        # current camera are authoritative for navigation and
                        # adjacency after the native action has committed.
                        $livePoint = Convert-MapCellToClientPoint `
                            -X ([int] $liveUnit.X) -Y ([int] $liveUnit.Y) `
                            -Transform $liveTransform
                        $positions[[int] $liveUnit.Unit] =
                            [pscustomobject] @{
                                X = [int] $livePoint.X
                                Y = [int] $livePoint.Y
                            }
                    }
                }
                foreach ($objectiveUnit in $objectiveUnitSlots) {
                    if ($script:playthroughDefeatedEnemies.Contains(
                            [int] $objectiveUnit)) {
                        continue
                    }
                    if ($positions.ContainsKey($objectiveUnit)) {
                        $objectiveLastRenderedPositions[$objectiveUnit] =
                            $positions[$objectiveUnit]
                    } elseif ($objectiveLastRenderedPositions.ContainsKey(
                            $objectiveUnit)) {
                        $positions[$objectiveUnit] =
                            $objectiveLastRenderedPositions[$objectiveUnit]
                    }
                }
                $latestStatuses = Get-LatestUnitStatuses
                # Detect native healing from state rather than guessing from
                # unit distance or class. A surviving enemy whose HP rises
                # between status snapshots has received restoration; keep it
                # as the coordinated focus target so several actors can defeat
                # it in the same player phase before it heals again.
                $healingFocusCandidates = @()
                foreach ($statusUnit in @($enemyUnits)) {
                    $statusUnitId = [int] $statusUnit
                    if (-not $latestStatuses.ContainsKey($statusUnitId)) {
                        continue
                    }
                    $statusSnapshot = $latestStatuses[$statusUnitId]
                    if ($script:playthroughEnemyStatusBaseline.ContainsKey(
                            $statusUnitId)) {
                        $previousStatus =
                            ${script:playthroughEnemyStatusBaseline}[
                                $statusUnitId]
                        $hpGain = [int] $statusSnapshot.Hp -
                            [int] $previousStatus.Hp
                        $resourceSpent = [int] $previousStatus.Resource -
                            [int] $statusSnapshot.Resource
                        if (($objectiveUnitSlots.Count -eq 0 -or
                                $objectiveUnitSlots -contains
                                    $statusUnitId) -and
                                [int] $previousStatus.Hp -gt 0 -and
                                [int] $statusSnapshot.Hp -gt 0 -and
                                ($hpGain -gt 0 -or
                                    $resourceSpent -gt 0)) {
                            $healingFocusCandidates += [pscustomobject] @{
                                Unit = $statusUnitId
                                HpGain = $hpGain
                                ResourceSpent = $resourceSpent
                                Hp = [int] $statusSnapshot.Hp
                            }
                        }
                    }
                    $script:playthroughEnemyStatusBaseline[$statusUnitId] =
                        [pscustomobject] @{
                            Hp = [int] $statusSnapshot.Hp
                            Resource = [int] $statusSnapshot.Resource
                        }
                }
                if ($healingFocusCandidates.Count -gt 0) {
                    $focusStatusStillAlive =
                        $script:playthroughFocusTargetUnit -ge 0 -and
                        -not $script:playthroughDefeatedEnemies.Contains(
                            [int] $script:playthroughFocusTargetUnit) -and
                        ((-not $latestStatuses.ContainsKey(
                            [int] $script:playthroughFocusTargetUnit)) -or
                            [int] $latestStatuses[
                                [int] $script:playthroughFocusTargetUnit].Hp -gt
                                0)
                    $healingFocusTarget = $healingFocusCandidates |
                        Sort-Object @{ Expression = { $_.HpGain };
                            Descending = $true },
                            @{ Expression = { $_.ResourceSpent };
                                Descending = $true },
                            Hp, Unit |
                        Select-Object -First 1
                    if (-not $focusStatusStillAlive -and
                            $script:playthroughFocusTargetUnit -ne
                            [int] $healingFocusTarget.Unit) {
                        $script:playthroughFocusTargetUnit =
                            [int] $healingFocusTarget.Unit
                        Write-Output (('playthrough focus target selected: ' +
                            'unit={0} hp={1} reason=heal-gain={2} ' +
                            'resource-spent={3}') -f
                            $healingFocusTarget.Unit,
                            $healingFocusTarget.Hp,
                            $healingFocusTarget.HpGain,
                            $healingFocusTarget.ResourceSpent)
                    }
                }
                # Rendered sprites can survive the final animation frame while
                # the unit record may already have zero HP. HP is the
                # authoritative liveness field; status values remain transient
                # action/control states and must not decide target eligibility.
                # A defeated unit can also leave its last unit-status snapshot
                # behind while the native side-round marks the live record
                # config=3 and clears its coordinates. Intersect with the live
                # config=2 roster so a counterattack kill is not chased as a
                # phantom target at an out-of-range cell.
                $liveEnemySlots = @(Get-LiveBattleUnitRoster |
                    Where-Object { $_.Side -eq 'enemy' } |
                    ForEach-Object { [int] $_.Unit })
                $renderedLiveEnemies = @($enemyUnits | Where-Object {
                    -not $script:playthroughDefeatedEnemies.Contains([int] $_) -and
                        $positions.ContainsKey($_) -and
                        $liveEnemySlots -contains [int] $_ })
                $aliveEnemies = @($renderedLiveEnemies | Where-Object {
                        (-not $latestStatuses.ContainsKey($_) -or
                            $latestStatuses[$_].Hp -gt 0)
                })
                if ($aliveEnemies.Count -eq 0 -and
                        $loadedSaveEnemyCells.Count -gt 0) {
                    $playthroughLoopStage = 'viewport-scroll'
                    $viewportTransform = Get-LatestMapCursorTransform
                    if ($null -ne $viewportTransform) {
                        $viewportCenterX = $viewportTransform.ViewportLeft +
                            [int] ($viewportTransform.ViewportWidth / 2)
                        $viewportCenterY = $viewportTransform.ViewportTop +
                            [int] ($viewportTransform.ViewportHeight / 2)
                        $scrollEnemy = @($loadedSaveEnemyCells |
                            Where-Object {
                                -not $script:playthroughDefeatedEnemies.Contains(
                                    [int] $_.Unit)
                            } | ForEach-Object {
                                $point = Convert-MapCellToClientPoint `
                                    -X $_.X -Y $_.Y `
                                    -Transform $viewportTransform
                                [pscustomobject] @{
                                    Cell = $_
                                    Point = $point
                                    Distance = [Math]::Abs(
                                        $point.X - $viewportCenterX) +
                                        [Math]::Abs(
                                            $point.Y - $viewportCenterY)
                                }
                            } | Sort-Object Distance | Select-Object -First 1)
                        $viewportDiagnostic = ('loaded={0}; candidates={1}; ' +
                            'defeated={2}; origin={3},{4}') -f
                            $loadedSaveEnemyCells.Count,
                            $scrollEnemy.Count,
                            ($script:playthroughDefeatedEnemies.Count),
                            $viewportTransform.OriginX,
                            $viewportTransform.OriginY
                        if ($viewportDiagnostic -ne
                                $playthroughViewportDiagnostic) {
                            $playthroughViewportDiagnostic =
                                $viewportDiagnostic
                            Write-Output (('playthrough viewport scan: ' +
                                $viewportDiagnostic))
                        }
                        if ($scrollEnemy.Count -gt 0) {
                            $scrollPoint = $scrollEnemy[0].Point
                            $scrollDirection = $null
                            if ($scrollPoint.Y -lt
                                    $viewportTransform.ViewportTop) {
                                $scrollDirection = 'up'
                            } elseif ($scrollPoint.Y -ge
                                    ($viewportTransform.ViewportTop +
                                        $viewportTransform.ViewportHeight)) {
                                $scrollDirection = 'down'
                            } elseif ($scrollPoint.X -lt
                                    $viewportTransform.ViewportLeft) {
                                $scrollDirection = 'left'
                            } elseif ($scrollPoint.X -ge
                                    ($viewportTransform.ViewportLeft +
                                        $viewportTransform.ViewportWidth)) {
                                $scrollDirection = 'right'
                            }
                            if ($null -ne $scrollDirection) {
                                Write-Output (('playthrough viewport scroll: ' +
                                    'direction={0} target-unit={1} target-cell={2},{3}') -f
                                    $scrollDirection,
                                    $scrollEnemy[0].Cell.Unit,
                                    $scrollEnemy[0].Cell.X,
                                    $scrollEnemy[0].Cell.Y)
                                $scrollMoved =
                                    Invoke-PlaythroughViewportScroll `
                                        -Direction $scrollDirection
                                if ($scrollMoved) {
                                    $playthroughViewportScrollFailures = 0
                                    $playthroughTraceProgressAt = Get-Date
                                } else {
                                    ++$playthroughViewportScrollFailures
                                    if ($playthroughViewportScrollFailures -ge 3) {
                                        $scrollTrace = Get-RuntimeTraceTailText `
                                            -MaximumLength 32768
                                        throw (('playthrough viewport did not ' +
                                            'move after 3 edge-scroll attempts; ' +
                                            'direction={0}; target-unit={1}; ' +
                                            'target-cell={2},{3}; origin={4},{5}; ' +
                                            'recent native events: {6}') -f
                                            $scrollDirection,
                                            $scrollEnemy[0].Cell.Unit,
                                            $scrollEnemy[0].Cell.X,
                                            $scrollEnemy[0].Cell.Y,
                                            $viewportTransform.OriginX,
                                            $viewportTransform.OriginY,
                                            (($scrollTrace -split '\r?\n' |
                                                Where-Object {
                                                    $_ -match ('^(?:battle-|' +
                                                        'map-|readable-cursor|' +
                                                        'runtime-host)')
                                                } | Select-Object -Last 18) -join ' | '))
                                    }
                                }
                                continue
                            }
                        }
                    }
                }
                if ($CaptureVictoryEdgeCheckpointOnly -and
                        -not $victoryEdgeCheckpointCaptured) {
                    $statusDefeatedObjectives = @($objectiveUnitSlots |
                        Where-Object {
                            $snapshot = $latestStatuses[[int] $_]
                            $null -ne $snapshot -and $snapshot.Hp -le 0
                        })
                    $statusLiveObjectives = @($objectiveUnitSlots |
                        Where-Object {
                            $snapshot = $latestStatuses[[int] $_]
                            $null -eq $snapshot -or $snapshot.Hp -gt 0
                        })
                    $trackedDefeatedObjectives = @($objectiveUnitSlots |
                        Where-Object {
                            $script:playthroughDefeatedEnemies.Contains(
                                [int] $_)
                        })
                    $trackedLiveObjectives = @($objectiveUnitSlots |
                        Where-Object {
                            -not $script:playthroughDefeatedEnemies.Contains(
                                [int] $_)
                        })
                    if ((
                            $statusDefeatedObjectives.Count -gt 0 -and
                            $statusLiveObjectives.Count -gt 0) -or
                        (
                            $trackedDefeatedObjectives.Count -gt 0 -and
                            $trackedLiveObjectives.Count -gt 0)) {
                        $victoryEdgeCheckpointPending = $true
                    }
                }
                if ($aliveEnemies.Count -eq 0) {
                    $postBattleTrace = [string] (Get-RuntimeTraceText)
                    if ($renderedLiveEnemies.Count -gt 0) {
                        if ($null -eq $playthroughNoAliveEnemySince) {
                            $playthroughNoAliveEnemySince = Get-Date
                        } elseif (((Get-Date) -
                                $playthroughNoAliveEnemySince).TotalSeconds -ge 10) {
                            $statusDiagnostic = @($renderedLiveEnemies |
                                ForEach-Object {
                                    $snapshot = $latestStatuses[$_]
                                    '{0}:hp={1}:resource={2}:status={3}' -f
                                        $_, $(if ($null -eq $snapshot) {
                                            'missing'
                                        } else { $snapshot.Hp }),
                                        $(if ($null -eq $snapshot) {
                                            'missing'
                                        } else { $snapshot.Resource }),
                                        $(if ($null -eq $snapshot) {
                                            'missing'
                                        } else { $snapshot.Status })
                                }) -join ';'
                            throw (('battle has {0} rendered, non-defeated ' +
                                'enemies but every snapshot reports zero HP; ' +
                                'snapshots={1}; attacks={2} actions={3}') -f
                                $renderedLiveEnemies.Count, $statusDiagnostic,
                                $playthroughAttacks.Count, $playthroughActions)
                        }
                    } else {
                        $playthroughNoAliveEnemySince = $null
                    }
                    # Defeating the last objective does not end the native
                    # battle loop immediately. Scenario command 17 can still
                    # open post-battle text and action-restore hover waits.
                    # Those modals own input, so merely polling for the
                    # state-five marker turns a completed battle into a
                    # multi-minute timeout. Acknowledge only an input gate
                    # that is actually open; never click the map blindly.
                    $postBattleHoverBeginAt = $postBattleTrace.LastIndexOf(
                        'hover-wait phase=begin',
                        [StringComparison]::Ordinal)
                    $postBattleHoverCompleteAt = $postBattleTrace.LastIndexOf(
                        'hover-wait phase=complete',
                        [StringComparison]::Ordinal)
                    $postBattleDialogBegins = Get-CumulativeTraceMatchCount `
                        -TraceText $postBattleTrace `
                        -Pattern 'readable-dialog-box begin '
                    $postBattleDialogEnds = Get-CumulativeTraceMatchCount `
                        -TraceText $postBattleTrace `
                        -Pattern 'readable-dialog-box end '
                    if ($postBattleHoverBeginAt -gt
                            $postBattleHoverCompleteAt) {
                        $postBattlePoint = Get-LatestStoryClickPoint
                        if ($null -eq $postBattlePoint) {
                            $postBattlePoint = [pscustomobject] @{
                                X = 0x140
                                Y = 0xDC
                            }
                        }
                        Invoke-PlaythroughDialogueClick `
                            -X $postBattlePoint.X `
                            -Y $postBattlePoint.Y `
                            -RequireHoverCompletion
                    } elseif ($postBattleDialogBegins -gt
                            $postBattleDialogEnds) {
                        $postBattlePoint = Get-LatestStoryClickPoint
                        if ($null -eq $postBattlePoint) {
                            $postBattlePoint = [pscustomobject] @{
                                X = 0x140
                                Y = 0xDC
                            }
                        }
                        Invoke-PlaythroughDialogueClick `
                            -X $postBattlePoint.X `
                            -Y $postBattlePoint.Y
                    }
                    Start-Sleep -Milliseconds 500
                    continue
                }
                # The save header states the scenario objective, while the
                # battlefield still contains ordinary enemies on the route to
                # that unit. Keep every live enemy legal for an adjacent
                # attack, but navigate toward the declared objective. Mixing
                # those two sets lets the driver chase a reinforcement wave
                # until the native round limit, while ignoring blockers delays
                # the objective until the same limit.
                $objectiveProgressTargets = @($aliveEnemies | Where-Object {
                    $objectiveUnitSlots -contains [int] $_
                })
                $progressTargets = if ($objectiveProgressTargets.Count -gt 0) {
                    $objectiveProgressTargets
                } else {
                    $aliveEnemies
                }
                $legalAttackTargets = $aliveEnemies

                # In loaded-battle acceptance, target-select completion is the
                # authoritative menu-open event. Window enumeration can retain
                # the previous action button for one or more frames after the
                # action has already ended, which must not open a second actor.
                $openActionDialog = Get-OpenReadableDialogDescriptor
                $hasOpenActionDialog = $null -ne $openActionDialog -and
                    [int] $openActionDialog.Template -eq 0x0117 -and
                    $openActionDialog.Window -ne 0
                if ($script:playthroughActionMenuPending -or
                        $hasOpenActionDialog -or
                        (-not $ExerciseLoadedBattle -and
                            $windows -match
                                'id=1287 class=Button .* visible=True')) {
                    # The 0x117 menu is opened from the live battle record.
                    # render-map-unit is an animation/culling snapshot and can
                    # still describe the actor's pre-move sprite while the
                    # selector is already operating on its destination cell.
                    # Reading that snapshot here made a successful native
                    # target-select look non-adjacent afterwards, so the driver
                    # sent Wait and consumed the unit action. Adjacency must use
                    # the same live 0x24-byte records as the native selector.
                    $actionLiveUnits = @(Get-LiveBattleUnitRoster)
                    $actionLiveUnitsBySlot = @{}
                    foreach ($actionLiveUnit in $actionLiveUnits) {
                        $actionLiveUnitsBySlot[[int] $actionLiveUnit.Unit] =
                            $actionLiveUnit
                    }
                    if ($adjacentObjectiveEnabled -and
                            $actionLiveUnitsBySlot.ContainsKey(
                                $AdjacentObjectiveActorUnit) -and
                            $actionLiveUnitsBySlot.ContainsKey(
                                $AdjacentObjectiveTargetUnit)) {
                        $adjacentActorLive =
                            $actionLiveUnitsBySlot[$AdjacentObjectiveActorUnit]
                        $adjacentTargetLive =
                            $actionLiveUnitsBySlot[$AdjacentObjectiveTargetUnit]
                        if (([Math]::Abs($adjacentActorLive.X -
                                    $adjacentTargetLive.X) +
                                [Math]::Abs($adjacentActorLive.Y -
                                    $adjacentTargetLive.Y)) -le 1 -and
                                -not $adjacentObjectiveReached) {
                            $adjacentObjectiveReached = $true
                            $script:playthroughPositionalVisitedCells.Clear()
                            Write-Output (('adjacent objective reached: ' +
                                'actor={0} target={1} actor-cell={2},{3} ' +
                                'target-cell={4},{5}') -f
                                $AdjacentObjectiveActorUnit,
                                $AdjacentObjectiveTargetUnit,
                                $adjacentActorLive.X, $adjacentActorLive.Y,
                                $adjacentTargetLive.X,
                                $adjacentTargetLive.Y)
                        }
                    }
                    $unitPosition = $positions[$unit]
                    $actorCellX = $null
                    $actorCellY = $null
                    if ($actionLiveUnitsBySlot.ContainsKey([int] $unit)) {
                        $liveActor = $actionLiveUnitsBySlot[[int] $unit]
                        $actorCellX = [int] $liveActor.X
                        $actorCellY = [int] $liveActor.Y
                    }
                    # The native action menu is published before the actor's
                    # 0x24-byte record necessarily commits its destination
                    # coordinates. At that instant the target-selection trace
                    # is authoritative: it contains the cell the native
                    # selector accepted and from which adjacency must be
                    # evaluated. Using the stale live record made a unit that
                    # had just moved next to a blocker choose Wait.
                    $actionTraceTail = [string] (Get-RuntimeTraceTailText `
                        -MaximumLength 1048576)
                    $actionBeginPattern = ('(?m)^battle-unit-action begin ' +
                        'unit={0}\r?$') -f [int] $unit
                    $actionBeginMatches = [regex]::Matches(
                        $actionTraceTail, $actionBeginPattern)
                    $selectedCellFromTrace = $false
                    if ($actionBeginMatches.Count -gt 0) {
                        $currentActionTrace = $actionTraceTail.Substring(
                            $actionBeginMatches[
                                $actionBeginMatches.Count - 1].Index)
                        $targetCellMatches = [regex]::Matches(
                            $currentActionTrace,
                            ('action-target-cursor=(?<x>\d+),(?<y>\d+) ' +
                                'available='))
                        if ($targetCellMatches.Count -gt 0) {
                            $selectedCell = $targetCellMatches[
                                $targetCellMatches.Count - 1]
                            $selectedCellX = [int] $selectedCell.Groups[
                                'x'].Value
                            $selectedCellY = [int] $selectedCell.Groups[
                                'y'].Value
                            # action-target-cursor is already expressed in map
                            # cells. Keep it separate from the client-space
                            # UnitPosition used to drive the attack UI.
                            $actorCellX = $selectedCellX
                            $actorCellY = $selectedCellY
                            $selectedTransform = Get-LatestMapCursorTransform
                            if ($null -ne $selectedTransform) {
                                $unitPosition = Convert-MapCellToClientPoint `
                                    -X $selectedCellX -Y $selectedCellY `
                                    -Transform $selectedTransform
                                $selectedCellFromTrace = $true
                            }
                        }
                    }
                    if ($null -eq $actorCellX -and
                            $actionLiveUnitsBySlot.ContainsKey([int] $unit)) {
                        $liveUnitPosition = $actionLiveUnitsBySlot[[int] $unit]
                        $actorCellX = [int] $liveUnitPosition.X
                        $actorCellY = [int] $liveUnitPosition.Y
                    }
                    if ($null -eq $unitPosition -and
                            $actionLiveUnitsBySlot.ContainsKey([int] $unit)) {
                        $liveUnitPosition = $actionLiveUnitsBySlot[[int] $unit]
                        $liveTransform = Get-LatestMapCursorTransform
                        if ($null -ne $liveTransform) {
                            $unitPosition = Convert-MapCellToClientPoint `
                                -X ([int] $liveUnitPosition.X) `
                                -Y ([int] $liveUnitPosition.Y) `
                                -Transform $liveTransform
                        }
                    }
                    $adjacentEnemies = @($legalAttackTargets | Where-Object {
                        $targetUnit = [int] $_
                        if ($null -eq $actorCellX -or
                                -not $actionLiveUnitsBySlot.ContainsKey(
                                $targetUnit)) {
                            return $false
                        }
                        $targetPosition =
                            $actionLiveUnitsBySlot[$targetUnit]
                        ([Math]::Abs($targetPosition.X - $actorCellX) +
                            [Math]::Abs(
                                $targetPosition.Y - $actorCellY)) -le 1
                    })
                    Write-Output (('playthrough action menu: unit={0} ' +
                        'cell={1},{2} screen={3},{4} adjacent={5} pending={6}') -f
                        $unit, $actorCellX, $actorCellY,
                        $unitPosition.X, $unitPosition.Y,
                        ($adjacentEnemies -join ','),
                        ($playthroughPendingActionTargets -join ','))
                    # A movement plan is not proof that an attack is legal. The
                    # native 0x117 readiness record uses expand=255 when no
                    # target is reachable, and older driver code incorrectly
                    # substituted the pending movement target here. That sent
                    # Attack without a target, reopened the menu, and wasted a
                    # full target-selection/cancel cycle. Reconcile pending
                    # targets against the live unit records so only a genuinely
                    # adjacent live enemy can authorize Attack.
                    if ($adjacentEnemies.Count -eq 0 -and
                            $playthroughPendingActionTargets.Count -gt 0) {
                        if ($actionLiveUnitsBySlot.ContainsKey([int] $unit)) {
                            $pendingUnitPosition =
                                $actionLiveUnitsBySlot[[int] $unit]
                            $adjacentEnemies = @(
                                $playthroughPendingActionTargets | Where-Object {
                                    $pendingTarget = [int] $_
                                    if ($script:playthroughDefeatedEnemies.
                                            Contains($pendingTarget) -or
                                            -not $actionLiveUnitsBySlot.
                                                ContainsKey($pendingTarget) -or
                                            $actionLiveUnitsBySlot[
                                                $pendingTarget].Side -ne
                                                'enemy') {
                                        return $false
                                    }
                                    $pendingTargetPosition =
                                        $actionLiveUnitsBySlot[$pendingTarget]
                                    ([Math]::Abs(
                                        $pendingTargetPosition.X -
                                            $pendingUnitPosition.X) +
                                        [Math]::Abs(
                                            $pendingTargetPosition.Y -
                                                $pendingUnitPosition.Y)) -le 1
                                })
                        }
                    }
                    if (-not $playthroughUnitMoved -and -not (
                            $ExerciseLoadedBattle -and
                                $adjacentEnemies.Count -gt 0)) {
                        if (Invoke-PlaythroughCancelAction) {
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                            Start-Sleep -Milliseconds 300
                            continue
                        }
                        throw 'playthrough could not close the residual unit action menu'
                    }
                    if ($CaptureVictoryEdgeCheckpointOnly -and
                            $victoryEdgeCheckpointPending -and
                            -not $victoryEdgeCheckpointCaptured) {
                        if (-not (Invoke-PlaythroughWaitAction)) {
                            throw ('victory-edge checkpoint wait action did not ' +
                                'close the native menu')
                        }
                        $playthroughPendingActionTargets = @()
                        $script:playthroughActionMenuPending = $false
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if ($adjacentObjectiveEnabled -and
                            $adjacentObjectiveReached -and
                            $unit -eq $AdjacentObjectiveActorUnit) {
                        if (-not (Invoke-PlaythroughWaitAction)) {
                            throw ('adjacent objective actor could not finish ' +
                                'its native action menu with Wait')
                        }
                        $playthroughPendingActionTargets = @()
                        $script:playthroughActionMenuPending = $false
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    # Chengdu's objective is a single commander behind
                    # several reinforcement waves. Once a strike unit has
                    # spent its movement budget advancing toward Liu Shan,
                    # choosing Attack on an ordinary adjacent guard pins the
                    # whole squad in endless rear-guard fights. The native
                    # action menu still offers Wait after moving, so use it
                    # unless the terminal objective itself is adjacent.
                    # Zero-movement turns may still attack normally.
                    $terminalEnemyAdjacent = @($adjacentEnemies |
                        Where-Object {
                            $objectiveUnitSlots -contains [int] $_
                        }).Count -gt 0
                    $skipOrdinaryAttack = $ExerciseLoadedBattle -and
                        $victoryTarget -eq '刘禅' -and
                        $objectiveUnitSlots.Count -eq 1 -and
                        [int] $objectiveUnitSlots[0] -eq 35 -and
                        $script:playthroughRealDisplacement -and
                        -not $terminalEnemyAdjacent
                    if ($adjacentEnemies.Count -gt 0) {
                        Write-Output (('playthrough action policy: unit={0} ' +
                            'real-move={1} adjacent={2} terminal={3} ' +
                            'skip-ordinary={4}') -f $unit,
                            $script:playthroughRealDisplacement,
                            ($adjacentEnemies -join ','),
                            $terminalEnemyAdjacent, $skipOrdinaryAttack)
                    }
                    if ($adjacentEnemies.Count -gt 0 -and
                            -not $skipOrdinaryAttack) {
                        if ($CaptureLoadedAttackCheckpoint) {
                            $loadedAttackCheckpointEvidence =
                                Save-PlaythroughBattleCheckpoint -SlotIndex 0
                            $loadedAttackCheckpointCaptured = $true
                            break
                        }
                        $attack = Get-PlaythroughAttackResult -Output @(
                            Invoke-PlaythroughAttackAction `
                                -Unit $unit `
                                -UnitX $unitPosition.X `
                                -UnitY $unitPosition.Y `
                                -PriorityUnits $objectiveUnitSlots `
                                -TerminalObjectiveUnits $objectiveUnitSlots `
                                -AllowNativeMiss)
                        if ($null -eq $attack) {
                            if ($script:playthroughActionMenuPending -or
                                    (Get-GameWindows) -match
                                        'id=1287 class=Button .* visible=True') {
                                if (-not (Invoke-PlaythroughWaitAction)) {
                                    throw ('playthrough wait action did not close ' +
                                        'the menu after an unavailable target')
                                }
                            }
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                        } else {
                            $playthroughPendingActionTargets = @()
                            $script:playthroughActionMenuPending = $false
                            ++$playthroughAttackAttempts
                            if ($attack.Missed) {
                                ++$playthroughNativeMisses
                                Write-Output (('playthrough native miss: ' +
                                    'attacker={0} target={1} HP={2}; ' +
                                    'attempts={3} misses={4}') -f
                                    $attack.Attacker, $attack.Target,
                                    $attack.After, $playthroughAttackAttempts,
                                    $playthroughNativeMisses)
                            } else {
                                $playthroughAttacks += $attack
                                if ($attack.After -eq 0) {
                                    [void] $script:playthroughDefeatedEnemies.Add(
                                        [int] $attack.Target)
                                    if (Save-VictoryEdgeCheckpointForAttack `
                                            -Attack $attack) {
                                        break
                                    }
                                } elseif (Save-VictoryEdgeCheckpointForAttack `
                                        -Attack $attack) {
                                    break
                                }
                                Write-Output (('playthrough attack: ' +
                                    'target={0} HP={1}->{2} ' +
                                    'total-attacks={3} attempts={4} misses={5}') -f
                                    $attack.Target, $attack.Before,
                                    $attack.After, $playthroughAttacks.Count,
                                    $playthroughAttackAttempts,
                                    $playthroughNativeMisses)
                                if ($LoadedBattleAttackOnly) { break }
                            }
                        }
                    } elseif (-not (Invoke-PlaythroughWaitAction)) {
                        throw 'playthrough wait action did not close the native menu'
                    } else {
                        $playthroughPendingActionTargets = @()
                        $script:playthroughActionMenuPending = $false
                    }
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 500
                    continue
                }

                $nativeCandidates = @(Get-PlaythroughActiveUnits)
                $assignedCandidateSnapshots =
                    Get-LatestAssignedBattleUnitSnapshots
                $liveFriendlySlots = @{}
                $liveFriendlyActionFlags = @{}
                $liveFriendlySelectionFlags = @{}
                foreach ($liveFriendlyUnit in
                        @(Get-LiveBattleUnitRoster | Where-Object {
                            $_.Side -eq 'friendly'
                        })) {
                    $liveFriendlySlots[[int] $liveFriendlyUnit.Unit] = $true
                    $liveFriendlyActionFlags[[int] $liveFriendlyUnit.Unit] =
                        [int] $liveFriendlyUnit.ActionFlags
                    $liveFriendlySelectionFlags[
                        [int] $liveFriendlyUnit.Unit] =
                            [int] $liveFriendlyUnit.SelectionFlags
                }
                $candidateUnits = @($nativeCandidates | Where-Object {
                    # Pipeline values recoverable from Select-Object can be
                    # PSObject-wrapped even when the native candidate list is
                    # typed as Int32. Normalize once before using the value as
                    # a hashtable key; otherwise ContainsKey can reject a live
                    # rendered unit whose integer key is present.
                    $candidate = [int] $_
                    $liveFriendlySlots.ContainsKey($candidate) -and
                        $positions.ContainsKey($candidate) -and
                        ((-not $liveFriendlySelectionFlags.ContainsKey(
                            $candidate)) -or
                            (([int] $liveFriendlySelectionFlags[
                                $candidate] -band 2) -eq 0)) -and
                        ((-not $liveFriendlyActionFlags.ContainsKey(
                            $candidate)) -or
                            (([int] $liveFriendlyActionFlags[
                                $candidate] -band 8) -eq 0)) -and
                        (($adjacentObjectiveEnabled -and
                            $candidate -eq $AdjacentObjectiveActorUnit -and
                            $assignedCandidateSnapshots.ContainsKey(
                                $candidate) -and
                            $assignedCandidateSnapshots[
                                $candidate].Status -eq 7) -or
                            (-not $latestStatuses.ContainsKey($candidate) -or
                                $latestStatuses[$candidate].Status -eq 7))
                } | Sort-Object {
                    if ($adjacentObjectiveEnabled -and
                            $_ -eq $AdjacentObjectiveActorUnit) {
                        # Let the escort spend its turns first and vacate the
                        # one-cell approach. Running the positional actor
                        # first made it confirm the current cell while every
                        # exit was occupied, then follow congestion penalties
                        # through the northern pocket for several rounds.
                        return [int]::MaxValue
                    }
                    # Keep the commander for last.  The generic driver walks
                    # toward the nearest enemy and previously fed unit zero
                    # into the front line before the rest of the army acted,
                    # making a commander death look like an integration
                    # failure.  Other controllable units should spend their
                    # actions first, then the commander can choose a safe
                    # zero-displacement action when no target is adjacent.
                    if ($_ -eq 0) { return [int]::MaxValue }
                    $candidatePosition = $positions[$_]
                    @($progressTargets | ForEach-Object {
                        $targetPosition = $positions[$_]
                        [Math]::Abs($targetPosition.X - $candidatePosition.X) +
                            [Math]::Abs($targetPosition.Y - $candidatePosition.Y)
                    } | Measure-Object -Minimum).Minimum
                })
                if ($adjacentObjectiveEnabled) {
                    if ($playthroughPositionalActorActedRound -eq
                            $playthroughRounds) {
                        # The native initial scan can keep the actor in its
                        # candidate list after the action has completed. The
                        # actor-first sort would otherwise select it again on
                        # every loop iteration and never reach the escort.
                        $candidateUnits = @($candidateUnits | Where-Object {
                            [int] $_ -ne $AdjacentObjectiveActorUnit
                        })
                        if ($candidateUnits.Count -eq 0 -and
                                $nativeCandidates -contains
                                    $AdjacentObjectiveActorUnit) {
                            # The candidate list can republish the commander
                            # after the next friendly unit acts, even though its
                            # own paired action trace already closed in this
                            # round (observed in scenario 41 after the
                            # reinforcement line). Once every other candidate
                            # is spent, this stale republished actor is not a
                            # second turn; cross the native end-of-round path.
                            Write-Output (('adjacent objective: actor={0} ' +
                                'already acted in round {1}; native candidate ' +
                                'list republished it after the escort; ' +
                                'advancing through the native end-of-round ' +
                                'path') -f $AdjacentObjectiveActorUnit,
                                $playthroughRounds)
                            if (-not (Invoke-PlaythroughEndFriendlyRound)) {
                                throw ('adjacent objective could not end ' +
                                    'friendly round {0} after the native ' +
                                    'candidate list republished its already-' +
                                    'acted commander' -f $playthroughRounds)
                            }
                            Start-Sleep -Milliseconds 500
                            continue
                        }
                    } elseif (-not ($candidateUnits -contains
                            $AdjacentObjectiveActorUnit)) {
                        # The native active-unit list can temporarily publish
                        # the actor while driver-side readiness flags or a
                        # rendered position are still settling. It also drops
                        # the actor as soon as target selection begins, before
                        # the movement/action menu has finished. Neither state
                        # means the turn may be skipped: doing so cancels the
                        # pending move and made scenario 41 loop forever.
                        $actorInNativeCandidates = $nativeCandidates -contains
                            $AdjacentObjectiveActorUnit
                        $actorActionBeginCount =
                            Get-CumulativeTraceMatchCount -TraceText $trace `
                                -Pattern (('(?m)^battle-unit-action begin ' +
                                    'unit={0}\r?$') -f
                                    $AdjacentObjectiveActorUnit)
                        $actorActionEndCount =
                            Get-CumulativeTraceMatchCount -TraceText $trace `
                                -Pattern (('(?m)^battle-unit-action end ' +
                                    'unit={0}\b') -f
                                    $AdjacentObjectiveActorUnit)
                        $actorActionInFlight =
                            $actorActionBeginCount -gt $actorActionEndCount
                        if ($actorActionInFlight) {
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        $actorActionCompleted =
                            $actorActionEndCount -gt $actorActionBeginCount
                        if ($actorActionCompleted -and
                                $candidateUnits.Count -eq 0) {
                            # The candidate-count list can retain the actor for
                            # a frame after the action trace has completed. Its
                            # live action flags may already be back to 0x06,
                            # which does not contain the recovered spent bit
                            # 0x08. The paired begin/end records are the
                            # stronger evidence and prevent a false five-second
                            # rejection at the end of the friendly phase.
                            Write-Output (('adjacent objective: actor={0} ' +
                                'completed round {1}; action trace closed; ' +
                                'advancing through the native end-of-round path') -f
                                $AdjacentObjectiveActorUnit,
                                $playthroughRounds)
                            if (Invoke-PlaythroughEndFriendlyRound) {
                                $playthroughPositionalActorActedRound =
                                    $playthroughRounds
                                Start-Sleep -Milliseconds 500
                                continue
                            }
                        }
                        if ($playthroughPositionalActorActedRound -eq
                                $playthroughRounds) {
                            if ($candidateUnits.Count -eq 0) {
                                # The native end-round confirmation and
                                # transition still execute in full once every
                                # friendly record has spent its action.
                                Write-Output (('adjacent objective: actor={0} ' +
                                    'completed round {1}; no friendly action ' +
                                    'remains, advancing through the native ' +
                                    'end-of-round path') -f
                                    $AdjacentObjectiveActorUnit,
                                    $playthroughRounds)
                                if (-not (Invoke-PlaythroughEndFriendlyRound)) {
                                    Write-Output (('adjacent objective: no ' +
                                        'safe empty map cell was available to ' +
                                        'confirm the round end after actor={0}; ' +
                                        'spending remaining native friendly ' +
                                        'actions') -f
                                        $AdjacentObjectiveActorUnit)
                                    $playthroughPositionalActorActedRound = -1
                                    Start-Sleep -Milliseconds 250
                                    continue
                                }
                                Start-Sleep -Milliseconds 500
                                continue
                            }
                            # The actor consumes one action per round. Ending
                            # the phase here left its escort idle while the
                            # reinforcement line reopened the route ahead of
                            # the actor. Spend the other native candidates
                            # first so they can clear and hold that corridor.
                            Write-Output (('adjacent objective: actor={0} ' +
                                'completed round {1}; spending remaining ' +
                                'friendly candidates={2}') -f
                                $AdjacentObjectiveActorUnit,
                                $playthroughRounds,
                                ($candidateUnits -join ','))
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        if ($actorInNativeCandidates -and
                                $candidateUnits.Count -le 1) {
                            # The native initial scan lists every eligible
                            # friendly record, including records that the
                            # selected-action entry will immediately reject.
                            # Selection bit two is the recovered state-six
                            # predicate; action bit eight is the state-five
                            # predicate. Either one means this unit cannot act
                            # in the current round and the player phase must be
                            # advanced through the native end-of-round path.
                            $actorSelectionBlocked =
                                $liveFriendlySelectionFlags.ContainsKey(
                                    $AdjacentObjectiveActorUnit) -and
                                (([int] $liveFriendlySelectionFlags[
                                    $AdjacentObjectiveActorUnit] -band 2) -ne 0)
                            $actorActionBlocked =
                                $liveFriendlyActionFlags.ContainsKey(
                                    $AdjacentObjectiveActorUnit) -and
                                (([int] $liveFriendlyActionFlags[
                                    $AdjacentObjectiveActorUnit] -band 8) -ne 0)
                            if (-not $actorSelectionBlocked -and
                                    -not $actorActionBlocked) {
                                # A missing rendered position or a lagging live
                                # snapshot is transient; wait for the normal
                                # candidate refresh instead of consuming the
                                # actor's turn.
                                Start-Sleep -Milliseconds 250
                                continue
                            }
                        }
                        # The actor has completed or is blocked for this round,
                        # but the rest of the army can still clear the route to
                        # the positional target. Let the generic native action
                        # loop spend those candidates before ending the phase;
                        # ending after one action per round caused the actor to
                        # reach the native round limit with its escort idle.
                        if ($candidateUnits.Count -eq 0) {
                            Write-Output (('adjacent objective: actor={0} ' +
                                'cannot act in this phase and no other ' +
                                'friendly candidate remains; ending round ' +
                                '(native candidates={1})') -f
                                $AdjacentObjectiveActorUnit,
                                ($nativeCandidates -join ','))
                            if (-not (Invoke-PlaythroughEndFriendlyRound)) {
                                throw ('adjacent objective could not end the ' +
                                    'friendly round after actor={0} completed ' +
                                    'its action' -f
                                    $AdjacentObjectiveActorUnit)
                            }
                            Start-Sleep -Milliseconds 500
                            continue
                        }
                    }
                }
                if ($candidateUnits.Count -gt 0) {
                    $candidateFilteredEmptySince = $null
                    $stallUnit = [int] $candidateUnits[0]
                    $stallLiveUnit = @($liveBattleUnits | Where-Object {
                        [int] $_.Unit -eq $stallUnit
                    }) | Select-Object -First 1
                    $stallPosition = if ($null -ne $stallLiveUnit) {
                        [pscustomobject] @{
                            X = [int] $stallLiveUnit.X
                            Y = [int] $stallLiveUnit.Y
                        }
                    } else {
                        $positions[$stallUnit]
                    }
                    # Rendered sprites are viewport-relative and can remain at
                    # one screen cell while the native record moves through the
                    # map. They can also stay unchanged while the actor fights a
                    # blocker before the declared objective becomes adjacent.
                    # Use the authoritative live records and every live enemy
                    # for stall detection so a legitimate blocker attack counts
                    # as progress without hiding a truly unproductive loop.
                    $stallTargets = @($aliveEnemies | Sort-Object {
                        [int] $_
                    } | ForEach-Object {
                        $target = [int] $_
                        $targetLiveUnit = @($liveBattleUnits | Where-Object {
                            [int] $_.Unit -eq $target
                        }) | Select-Object -First 1
                        $targetPosition = if ($null -ne $targetLiveUnit) {
                            [pscustomobject] @{
                                X = [int] $targetLiveUnit.X
                                Y = [int] $targetLiveUnit.Y
                            }
                        } else {
                            $positions[$target]
                        }
                        $targetHp = if ($latestStatuses.ContainsKey($target)) {
                            $latestStatuses[$target].Hp
                        } else {
                            -1
                        }
                        '{0}@{1},{2}:{3}' -f $target,
                            $targetPosition.X, $targetPosition.Y, $targetHp
                    })
                    $stallSignature = '{0}@{1},{2}|{3}' -f $stallUnit,
                        $stallPosition.X, $stallPosition.Y,
                        ($stallTargets -join ';')
                    if ($stallSignature -ne $playthroughStallSignature) {
                        $playthroughStallSignature = $stallSignature
                        $playthroughStallSince = Get-Date
                    } elseif (((Get-Date) -
                            $playthroughStallSince).TotalSeconds -ge
                            $PlaythroughStallTimeoutSeconds) {
                        $stallTrace = Get-RuntimeTraceTailText `
                            -MaximumLength 32768
                        throw (('battle made no candidate, position, target ' +
                            'or HP progress for {0} seconds; state={1}; ' +
                            'recent native events: {2}') -f
                            $PlaythroughStallTimeoutSeconds,
                            $stallSignature,
                            (($stallTrace -split '\r?\n' |
                                Where-Object {
                                    $_ -match ('^(?:battle-|action-|range-|' +
                                        'unit-action-|hover-wait|' +
                                        'readable-dialog-box|sequence-|' +
                                        'selected-unit-action|unit-status-)')
                                } | Select-Object -Last 18) -join ' | '))
                    }
                } else {
                    $playthroughStallSignature = ''
                    $playthroughStallSince = Get-Date
                }
                if ($candidateUnits.Count -eq 0) {
                    # Do not manufacture a candidate from a hard-coded roster.
                    # The native count-zero snapshot means this round has no
                    # remaining friendly action; let the phase transition run.
                    $candidateHasRenderedPosition = @($nativeCandidates |
                        Where-Object { $positions.ContainsKey([int] $_) }).
                        Count -gt 0
                    if ($nativeCandidates.Count -gt 0 -and
                            -not $candidateHasRenderedPosition) {
                        $candidateCells = @(
                            Get-PlaythroughActiveUnitCells |
                                Where-Object {
                                    $nativeCandidates -contains
                                        [int] $_.Unit
                                })
                        $candidateTransform =
                            Get-LatestMapCursorTransform
                        if ($candidateCells.Count -gt 0 -and
                                $null -ne $candidateTransform) {
                            $candidateCell = $candidateCells[0]
                            $candidatePoint = Convert-MapCellToClientPoint `
                                -X $candidateCell.X -Y $candidateCell.Y `
                                -Transform $candidateTransform -Center
                            $candidatePacked =
                                (($candidatePoint.Y -band 0xffff) -shl 16) -bor
                                    ($candidatePoint.X -band 0xffff)
                            $candidateHoverLines = @(& $controlInvoker `
                                -ProcessId $gameProcessId `
                                -DesktopName $desktopName `
                                -ControlId 0 `
                                -WindowMatchControlId 113 `
                                -Message 0x0200 `
                                -LParam $candidatePacked `
                                -MoveCursor `
                                -Post `
                                -Activate)
                            if ($candidateHoverLines |
                                    Where-Object { "$_" -eq 'sent' }) {
                                ++$candidateHoverCount
                                Start-Sleep -Milliseconds 100
                                continue
                            }
                        }
                        if ($null -eq $candidateWithoutRenderedPositionSince) {
                            $candidateWithoutRenderedPositionSince = Get-Date
                        } elseif (((Get-Date) -
                                $candidateWithoutRenderedPositionSince).
                                TotalSeconds -ge 3) {
                            $diagnosticTail = Get-RuntimeTraceTailText `
                                -MaximumLength 32768
                            throw (('native active-round candidates {0} have ' +
                                'no rendered map position for three seconds; ' +
                                'trace tail: {1}') -f
                                ($nativeCandidates -join ','),
                                ($diagnosticTail -split '\r?\n' |
                                    Select-Object -Last 16 |
                                    Out-String).Trim())
                        }
                    } else {
                        $candidateWithoutRenderedPositionSince = $null
                        if ($nativeCandidates.Count -eq 0) {
                            $candidateFilteredEmptySince = $null
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        if ($null -eq $candidateFilteredEmptySince) {
                            $candidateFilteredEmptySince = Get-Date
                        } elseif (((Get-Date) -
                                $candidateFilteredEmptySince).TotalSeconds -ge 5) {
                            $candidateFilterDetails = @($nativeCandidates |
                                ForEach-Object {
                                    $candidate = [int] $_
                                    $liveFlags = if (
                                        $liveFriendlyActionFlags.ContainsKey(
                                            $candidate)) {
                                        $liveFriendlyActionFlags[$candidate]
                                    } else {
                                        'missing'
                                    }
                                    $assignedState = if (
                                        $assignedCandidateSnapshots.
                                            ContainsKey($candidate)) {
                                        $snapshot =
                                            $assignedCandidateSnapshots[
                                                $candidate]
                                        'selection={0},action={1}' -f
                                            $snapshot.Flags,
                                            $snapshot.ActionState
                                    } else {
                                        'missing'
                                    }
                                    $status = if ($latestStatuses.ContainsKey(
                                            $candidate)) {
                                        $latestStatuses[$candidate].Status
                                    } else {
                                        'missing'
                                    }
                                    '{0}:live-action-flags={1};assigned={2};status={3}' -f
                                        $candidate, $liveFlags, $assignedState,
                                        $status
                                })
                            throw (('native active-round candidates {0} were ' +
                                'all rejected by the acceptance filters for ' +
                                'five seconds: {1}') -f
                                ($nativeCandidates -join ','),
                                ($candidateFilterDetails -join '; '))
                        }
                    }
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $candidateWithoutRenderedPositionSince = $null
                # A battle round starts in movement selection. Clicking the
                # friendly unit itself selects its current cell and therefore
                # opens the action menu without moving. The original ordering
                # is hover/select the unit, click a reachable destination, move
                # through the native path, and only then open the action menu.
                # Click the destination directly; the active-round input layer
                # resolves movement-range occupants to the unit being moved.
                $unit = [int] $candidateUnits[0]
                $script:playthroughRealDisplacement = $false
                $unitPosition = $positions[$unit]
                # The rendered sprite table is intentionally a paint-order
                # snapshot and can still contain the previous enemy-phase cell
                # when a new friendly round is published. Convert the live
                # 0x24-byte unit record through the current map transform
                # before computing adjacency or a self-cell confirmation;
                # otherwise a stale screen point can turn the current-cell
                # click into an out-of-range destination while the native
                # target selector remains open.
                $movementLiveUnit = @(Get-LiveBattleUnitRoster |
                    Where-Object { [int] $_.Unit -eq $unit }) |
                    Select-Object -First 1
                $movementTransform = Get-LatestMapCursorTransform
                if ($null -ne $movementLiveUnit -and
                        $null -ne $movementTransform) {
                    $unitPosition = Convert-MapCellToClientPoint `
                        -X ([int] $movementLiveUnit.X) `
                        -Y ([int] $movementLiveUnit.Y) `
                        -Transform $movementTransform
                }
                Write-Output (('playthrough movement candidate: unit={0} ' +
                    'x={1} y={2}') -f $unit, $unitPosition.X,
                    $unitPosition.Y)
                $movementLiveTargets = @{}
                foreach ($movementLiveCandidate in $liveBattleUnits) {
                    $movementLiveTargets[
                        [int] $movementLiveCandidate.Unit] =
                            $movementLiveCandidate
                }
                $adjacentProgressTargets = @($progressTargets |
                    Where-Object {
                        $targetId = [int] $_
                        if ($null -ne $movementLiveUnit -and
                                $movementLiveTargets.ContainsKey($targetId)) {
                            $liveTarget =
                                $movementLiveTargets[$targetId]
                            return (([Math]::Abs(
                                        [int] $liveTarget.X -
                                            [int] $movementLiveUnit.X) +
                                    [Math]::Abs(
                                        [int] $liveTarget.Y -
                                            [int] $movementLiveUnit.Y)) -le 1)
                        }
                        if (-not $positions.ContainsKey($targetId)) {
                            return $false
                        }
                        $targetPosition = $positions[$targetId]
                        (([Math]::Abs($targetPosition.X - $unitPosition.X) +
                            [Math]::Abs(
                                $targetPosition.Y - $unitPosition.Y)) -le 72)
                    })
                $currentCellKey = '{0},{1}' -f $unitPosition.X,
                    $unitPosition.Y
                $selfCellKey = '{0}:{1}' -f $unit, $currentCellKey
                # Being next to an ordinary blocker must not freeze the unit at
                # its current cell for the rest of the battle. The original
                # turn flow permits moving to a better cell and only then
                # opening the action menu. Use the zero-displacement shortcut
                # when the declared objective itself is adjacent, or when no
                # objective was supplied; otherwise let the native movement
                # selector advance toward that objective.
                $adjacentTerminalTargets = @($adjacentProgressTargets |
                    Where-Object { $objectiveUnitSlots -contains [int] $_ })
                $confirmCurrentCell = if ($objectiveUnitSlots.Count -gt 0) {
                    $adjacentTerminalTargets.Count -gt 0
                } else {
                    $adjacentProgressTargets.Count -gt 0
                }
                # The Chengdu palace has two one-cell gates and a narrow
                # central corridor. Sending all fourteen actors at once makes
                # them block each other in the gate and waste the native turn
                # limit. Keep the six mobile actors already near the front
                # (Xiahou Dun, Cao Zhang, Zhang Liao, Dian Wei, Li Dian and
                # Liu Ye) as the strike group; everyone else holds position
                # and only fights if an enemy is already adjacent.
                $loadedRearGuard = $ExerciseLoadedBattle -and
                    $victoryTarget -eq '韩遂' -and
                    @(3, 4, 6, 8) -contains [int] $unit
                if ($loadedRearGuard -or ($ExerciseLoadedBattle -and
                        $victoryTarget -eq '刘禅' -and
                        $objectiveUnitSlots.Count -eq 1 -and
                        [int] $objectiveUnitSlots[0] -eq 35 -and
                        @(10, 11, 12, 13, 14) -contains [int] $unit)) {
                    $confirmCurrentCell = $true
                }
                if ($confirmCurrentCell -and
                        -not $script:playthroughRejectedDestinations.
                            ContainsKey($currentCellKey) -and
                        -not $script:playthroughUnavailableSelfCells.
                            ContainsKey($selfCellKey)) {
                    # An adjacent target does not require a movement detour.
                    # Confirm the current cell through the same native target
                    # selector; this opens the action menu after the native
                    # movement step completes (with zero displacement). The
                    # previous search could spend a target-selection timeout on
                    # dozens of unnecessary cells before trying this path.
                    Write-Output (('playthrough movement candidate: ' +
                        'unit={0} already adjacent to target(s) {1}; ' +
                        'confirming current cell') -f $unit,
                        $(if ($objectiveUnitSlots.Count -gt 0) {
                            $adjacentTerminalTargets -join ','
                        } else {
                            $adjacentProgressTargets -join ','
                        }))
                    $playthroughPendingActionTargets =
                        @($(if ($objectiveUnitSlots.Count -gt 0) {
                            $adjacentTerminalTargets
                        } else {
                            $adjacentProgressTargets
                        }))
                    $currentActivated = Start-PlaythroughUnitAction `
                        -Unit $unit `
                        -X $unitPosition.X `
                        -Y $unitPosition.Y `
                        -Attempts 2
                    if ($null -eq $currentActivated) {
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if ($currentActivated) {
                        $unitPosition = [pscustomobject] @{
                            X = [int] $currentActivated.X
                            Y = [int] $currentActivated.Y
                        }
                        $currentDestination = Invoke-PlaythroughDestination `
                            -X $unitPosition.X `
                            -Y $unitPosition.Y `
                            -Unit $unit `
                            -AllowSelfCell
                        if ($null -eq $currentDestination) {
                            # The action menu can dismiss itself before the
                            # target helper observes a visible window. It is
                            # still a definitive failure of this self-cell
                            # confirmation and must not be retried next round.
                            $script:playthroughUnavailableSelfCells[
                                $selfCellKey] = $true
                            $playthroughPendingActionTargets = @()
                            ++$playthroughActions
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        if ($currentDestination) {
                            $playthroughUnitMoved = $true
                            ++$playthroughActions
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        # The native selector can explicitly report the current
                        # cell as unavailable even when the unit is spatially
                        # adjacent. Remember that result and move on to the real
                        # reachable-cell scan instead of reopening the same
                        # cancelled action menu forever.
                        $selfEndBefore =
                            Get-CumulativeTraceMatchCount `
                                -TraceText (Get-RuntimeTraceText) `
                                -Pattern ('battle-unit-action end unit={0}\b' -f
                                    $unit)
                        $selfEndDeadline = (Get-Date).AddSeconds(2)
                        do {
                            Start-Sleep -Milliseconds 50
                            $selfEndAfter =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText (Get-RuntimeTraceText) `
                                    -Pattern ('battle-unit-action end unit={0}\b' -f
                                        $unit)
                            if ($selfEndAfter -gt $selfEndBefore) { break }
                        } while ((Get-Date) -lt $selfEndDeadline)
                        if ($selfEndAfter -le $selfEndBefore) {
                            # A rejected current-cell probe may leave the native
                            # selector active. Return to the map before the next
                            # round-ready wait, otherwise that waiter can never
                            # observe a new round and reports a false failure.
                            [void] (Invoke-PlaythroughRightClickCancel)
                        }
                        $script:playthroughRejectedDestinations[
                            $currentCellKey] = $true
                        $script:playthroughUnavailableSelfCells[
                            $selfCellKey] = $true
                        $playthroughPendingActionTargets = @()
                    } elseif ((Get-GameWindows) -match
                            'id=1287 class=Button .* visible=True') {
                        $playthroughUnitMoved = $true
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                }
                $activationAttempts = 0
                $unitActionStarted = $false
                $dialogInterruptedActivation = $false
                while (-not $unitActionStarted) {
                    $unitActionStarted = Start-PlaythroughUnitAction `
                        -Unit $unit `
                        -X $unitPosition.X `
                        -Y $unitPosition.Y `
                        -Attempts 2
                    if ($unitActionStarted) { break }
                    if ($null -eq $unitActionStarted) {
                        $dialogInterruptedActivation = $true
                        break
                    }
                    if ((Get-GameWindows) -match
                            'id=1287 class=Button .* visible=True') {
                        break
                    }
                    ++$activationAttempts
                    if ($activationAttempts -ge 8) {
                        throw ('unit activation did not enter native target ' +
                            'selection for unit={0}' -f $unit)
                    }
                    Start-Sleep -Milliseconds 250
                }
                if ($dialogInterruptedActivation) {
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                if ($unitActionStarted) {
                    $unitPosition = [pscustomobject] @{
                        X = [int] $unitActionStarted.X
                        Y = [int] $unitActionStarted.Y
                    }
                }
                if (-not $unitActionStarted) {
                    $currentActionDialog =
                        Get-OpenReadableDialogDescriptor
                    $actionMenuAlreadyOpen =
                        ($null -ne $currentActionDialog -and
                            [int] $currentActionDialog.Template -eq 0x0117 -and
                            $currentActionDialog.Window -ne 0) -or
                        ((Get-GameWindows) -match
                            'id=1287 class=Button .* visible=True')
                    if ($actionMenuAlreadyOpen) {
                        # The movement click completed between the main-loop
                        # menu check and activation. Keep the native action in
                        # flight and let the action-menu branch consume it.
                        $script:playthroughActionMenuPending = $true
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    throw ('unit activation did not enter native target ' +
                        'selection for unit={0}' -f $unit)
                }
                # Range and budget diagnostics are emitted after the target
                # selector becomes ready. Let that native turn publish them
                # before deciding that the movement budget is unknown.
                Start-Sleep -Milliseconds 200
                # Entering target selection can recenter the native camera.
                # Rebind every live unit to the transform that owns the range
                # overlay before translating range cells into client points;
                # the rendered positions from the preceding round are stale.
                # Start-PlaythroughUnitAction already probed the recentered
                # viewport and captured the exact range owned by this action.
                # Probing the same center again is a no-op in the native
                # message loop and must not be mistaken for a stale transform.
                $actionTransform = $unitActionStarted.Transform
                $nativeRange = $unitActionStarted.NativeRange
                $actionLiveUnits = @(Get-LiveBattleUnitRoster)
                $assignedSnapshots = Get-LatestAssignedBattleUnitSnapshots
                $actionOccupiedCells = Get-LiveBattleOccupiedCells
                if ($null -ne $actionTransform -and
                        $actionLiveUnits.Count -gt 0) {
                    $actionPositions = @{}
                    foreach ($actionUnit in $actionLiveUnits) {
                        $actionX = [int] $actionUnit.X
                        $actionY = [int] $actionUnit.Y
                        if ($assignedSnapshots.ContainsKey(
                                [int] $actionUnit.Unit)) {
                            $assignedSnapshot =
                                $assignedSnapshots[[int] $actionUnit.Unit]
                            $actionX = [int] $assignedSnapshot.X
                            $actionY = [int] $assignedSnapshot.Y
                        }
                        if ($null -ne $nativeRange -and
                                [int] $actionUnit.Unit -eq [int] $unit) {
                            # The range header is the selector's authoritative
                            # origin and wins over both lagging position
                            # sources.
                            $actionX = [int] $nativeRange.StartX
                            $actionY = [int] $nativeRange.StartY
                        }
                        if ([int] $actionUnit.Unit -ne [int] $unit) {
                            $actionOccupiedCells[
                                ('{0},{1}' -f $actionX, $actionY)] = $true
                        }
                        $actionPositions[[int] $actionUnit.Unit] =
                            Convert-MapCellToClientPoint `
                                -X $actionX `
                                -Y $actionY `
                                -Transform $actionTransform
                    }
                    if ($actionPositions.ContainsKey([int] $unit)) {
                        $positions = $actionPositions
                        $unitPosition = $positions[[int] $unit]
                    }
                }
                $rangeMatches = [regex]::Matches(
                    (Get-RuntimeTraceText),
                    ('(?m)^range-start unit={0} .*? budget=(?<budget>\d+)' -f
                        [int] $unit))
                if ($rangeMatches.Count -eq 0) {
                    $rangeMatches = [regex]::Matches(
                        (Get-RuntimeTraceText),
                        ('(?m)^action-target-selection record={0} ' +
                            '.*? budget=(?<budget>\d+)' -f [int] $unit))
                }
                $movementBudget = if ($rangeMatches.Count -gt 0) {
                    [int] $rangeMatches[$rangeMatches.Count - 1].
                        Groups['budget'].Value
                } else {
                    -1
                }
                if ($movementBudget -lt 0 -and $null -ne $nativeRange) {
                    $movementBudget = [int] $nativeRange.Budget
                }
                if ($movementBudget -eq 0) {
                    # A native zero-budget action still needs the current-cell
                    # selection before its action menu can appear. Clicking an
                    # adjacent destination is invalid in this state.
                    $selfDestinationResult = Invoke-PlaythroughDestination `
                            -X $unitPosition.X `
                            -Y $unitPosition.Y `
                            -Unit $unit `
                            -AllowSelfCell
                    if ($null -eq $selfDestinationResult) {
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if (-not $selfDestinationResult) {
                        throw ([string]::Format(
                            'unit={0} could not open its action menu at the ' +
                            'current cell', [int] $unit))
                    }
                    $playthroughUnitMoved = $true
                    Start-Sleep -Milliseconds 300
                    continue
                }
                $playthroughUnitMoved = $false
                $script:playthroughRealDisplacement = $false

                $adjacentLiveEnemyUnits = @($legalAttackTargets |
                    Where-Object {
                        $adjacentCandidate = [int] $_
                        if ($script:playthroughDefeatedEnemies.Contains(
                                $adjacentCandidate)) {
                            return $false
                        }
                        if ($latestStatuses.ContainsKey($adjacentCandidate) -and
                                $latestStatuses[$adjacentCandidate].Hp -le 0) {
                            return $false
                        }
                        $adjacentLiveCell = @($actionLiveUnits |
                            Where-Object {
                                [int] $_.Unit -eq $adjacentCandidate
                            }) | Select-Object -First 1
                        if ($null -eq $adjacentLiveCell) { return $false }
                        ([Math]::Abs($nativeRange.StartX -
                            [int] $adjacentLiveCell.X) +
                            [Math]::Abs($nativeRange.StartY -
                                [int] $adjacentLiveCell.Y)) -eq 1
                    })
                # Movement navigation follows the declared objective only.
                # Letting an ordinary adjacent enemy join this set made the
                # actor's current cell the preferred destination every round:
                # it attacked the blocker, the blocker's native side round
                # restored it, and the actor never advanced toward the
                # objective. Adjacent enemies remain legal after movement in
                # the real 0x117 action menu; they must not steer navigation.
                $candidateTargetUnits = @($progressTargets |
                    Select-Object -Unique)
                $targetCandidates = @($candidateTargetUnits | ForEach-Object {
                    $candidateTarget = [int] $_
                    $targetPosition = $positions[$candidateTarget]
                    $targetHp = if ($latestStatuses.ContainsKey(
                            $candidateTarget)) {
                        [int] $latestStatuses[$candidateTarget].Hp
                    } else {
                        [int] 0x133
                    }
                    $targetDistance =
                        [Math]::Abs($targetPosition.X - $unitPosition.X) +
                            [Math]::Abs(
                                $targetPosition.Y - $unitPosition.Y)
                    $candidateLiveCell = @($actionLiveUnits |
                        Where-Object {
                            [int] $_.Unit -eq $candidateTarget
                        }) | Select-Object -First 1
                    $targetCellDistance = if (
                            $null -ne $candidateLiveCell) {
                        [Math]::Abs($nativeRange.StartX -
                            [int] $candidateLiveCell.X) +
                            [Math]::Abs($nativeRange.StartY -
                                [int] $candidateLiveCell.Y)
                    } else {
                        [int]::MaxValue
                    }
                    [pscustomobject] @{
                        Unit = $candidateTarget
                        Hp = $targetHp
                        Distance = $targetDistance
                        CellDistance = $targetCellDistance
                        # The native side round restores surviving records at
                        # the end of their phase. Merely taking the nearest
                        # enemy spreads attacks across a wave, allowing each
                        # almost-dead defender to recover before the next
                        # player round. Fold HP into the local navigation score
                        # so nearby weakened defenders receive coordinated
                        # follow-up attacks without chasing an off-screen wave.
                        FocusScore = $targetDistance +
                            [Math]::Min($targetHp, 0x133) * 0.75
                    }
                })
                # If the declared objective itself is adjacent, finish it.
                # Ordinary adjacent enemies cannot replace the route target
                # before movement; doing so deadlocks progress at the blocker.
                $adjacentTargetUnit = @($targetCandidates |
                    Where-Object { $_.CellDistance -eq 1 } |
                    Sort-Object Hp, Distance, Unit |
                    Select-Object -First 1 -ExpandProperty Unit)
                $focusTargetStillAlive =
                    $script:playthroughFocusTargetUnit -ge 0 -and
                    $candidateTargetUnits -contains
                        [int] $script:playthroughFocusTargetUnit
                if ($adjacentObjectiveEnabled) {
                    $layeredTargetUnit = if (
                            $adjacentTargetUnit.Count -gt 0) {
                        [int] $adjacentTargetUnit[0]
                    } else {
                        $targetCandidates |
                            Sort-Object FocusScore, Hp, Distance, Unit |
                            Select-Object -First 1 -ExpandProperty Unit
                    }
                    $targetUnit = $layeredTargetUnit
                } elseif ($focusTargetStillAlive) {
                    # Keep one focus target across every friendly unit and
                    # round. Some enemy classes restore tens of HP during the
                    # enemy phase; spreading damage across nearest targets let
                    # a healer undo each single attack. Persistent focus lets
                    # several actors converge and finish it in one player turn.
                    $targetUnit = [int] $script:playthroughFocusTargetUnit
                } else {
                    $layeredTargetUnit = if (
                            $adjacentTargetUnit.Count -gt 0) {
                        [int] $adjacentTargetUnit[0]
                    } else {
                        $targetCandidates |
                            Sort-Object FocusScore, Hp, Distance, Unit |
                            Select-Object -First 1 -ExpandProperty Unit
                    }
                    $targetUnit = [int] $layeredTargetUnit
                    $script:playthroughFocusTargetUnit = $targetUnit
                    $focusStatus = if ($latestStatuses.ContainsKey(
                            $targetUnit)) {
                        ' hp={0}' -f $latestStatuses[$targetUnit].Hp
                    } else {
                        ''
                    }
                    Write-Output (('playthrough focus target selected: ' +
                        'unit={0}{1}') -f $targetUnit, $focusStatus)
                }
                $targetPosition = if ($positions.ContainsKey($targetUnit)) {
                    $positions[$targetUnit]
                } else {
                    $fallbackLiveCell = @($actionLiveUnits |
                        Where-Object { [int] $_.Unit -eq [int] $targetUnit }) |
                        Select-Object -First 1
                    if ($null -ne $fallbackLiveCell) {
                        Convert-MapCellToClientPoint `
                            -X ([int] $fallbackLiveCell.X) `
                            -Y ([int] $fallbackLiveCell.Y) `
                            -Transform $actionTransform
                    } else {
                        $unitPosition
                    }
                }
                $playthroughPendingActionTargets = if (
                        $adjacentLiveEnemyUnits.Count -gt 0) {
                    @($adjacentLiveEnemyUnits)
                } else {
                    @([int] $targetUnit)
                }
                $targetLiveCell = @($actionLiveUnits | Where-Object {
                    [int] $_.Unit -eq [int] $targetUnit
                }) | Select-Object -First 1
                $targetCellX = if ($null -ne $targetLiveCell) {
                    [int] $targetLiveCell.X
                } else {
                    [int] $nativeRange.StartX + [int] [Math]::Round(
                        ($targetPosition.X - $unitPosition.X) / 0x30)
                }
                $targetCellY = if ($null -ne $targetLiveCell) {
                    [int] $targetLiveCell.Y
                } else {
                    [int] $nativeRange.StartY + [int] [Math]::Round(
                        ($targetPosition.Y - $unitPosition.Y) / 0x30)
                }
                $adjacentObjectiveActorActive = $adjacentObjectiveEnabled -and
                    [int] $unit -eq $AdjacentObjectiveActorUnit
                if ($ExerciseLoadedBattle -and [int] $unit -eq 0 -and
                        -not $adjacentObjectiveActorActive) {
                    # Loaded battles use Cao Cao's death as the defeat
                    # condition. When the scenario fields allied AI units
                    # (unit records whose side byte is 1), the commander
                    # fights alongside them: coalition
                    # battles such as the Hulao sortie cannot be won by
                    # the allies alone before the native round limit ends
                    # the battle as a defeat. Only retreat when no allied
                    # AI unit remains on the field.
                    $friendlyAllies = @(
                        Get-LiveBattleUnitRoster -IncludeAllies |
                            Where-Object { $_.Side -eq 'ally' })
                    # A lone commander (the only player-controlled unit in
                    # the round) cannot trade blows with a full enemy army:
                    # in Hanzhong (scenario 36) charging in killed Cao Cao
                    # in round two. Let the allied AI units engage while the
                    # commander withdraws to the far corner.
                    $loneCommander = @($nativeCandidates | Where-Object {
                        [int] $_ -ne [int] $unit }).Count -eq 0
                    if ($friendlyAllies.Count -gt 0 -and -not $loneCommander) {
                        Write-Output (('playthrough commander support: ' +
                            'unit=0 allies={1} target={2}') -f $unit,
                            (($friendlyAllies | ForEach-Object {
                                [int] $_.Unit }) -join ','), $targetUnit)
                    } else {
                        # Evacuate the commander away from the enemy mass.
                        # With other friendly units on the field, withdraw
                        # toward the one farthest from the nearest enemy so
                        # pursuers run into the army instead of pinning the
                        # commander alone in a corner (scenario 31). Only a
                        # commander without any friendly unit falls back to
                        # the far northeast corner.
                        $targetCellX = 39
                        $targetCellY = 0
                        $retreatFriends = @($actionLiveUnits |
                            Where-Object {
                                $_.Side -eq 'friendly' -and
                                    [int] $_.Unit -ne [int] $unit
                            })
                        if ($retreatFriends.Count -gt 0) {
                            $retreatEnemies = @($actionLiveUnits |
                                Where-Object { $_.Side -eq 'enemy' })
                            $bestSafety = -1
                            foreach ($retreatFriend in $retreatFriends) {
                                $nearestEnemy = 99
                                foreach ($retreatEnemy in $retreatEnemies) {
                                    $retreatDistance =
                                        [Math]::Abs(
                                            [int] $retreatFriend.X -
                                                [int] $retreatEnemy.X) +
                                        [Math]::Abs(
                                            [int] $retreatFriend.Y -
                                                [int] $retreatEnemy.Y)
                                    if ($retreatDistance -lt $nearestEnemy) {
                                        $nearestEnemy = $retreatDistance
                                    }
                                }
                                if ($nearestEnemy -gt $bestSafety) {
                                    $bestSafety = $nearestEnemy
                                    $targetCellX = [int] $retreatFriend.X
                                    $targetCellY = [int] $retreatFriend.Y
                                }
                            }
                        }
                        if ($null -ne $actionTransform) {
                            $targetPosition = Convert-MapCellToClientPoint `
                                -X $targetCellX -Y $targetCellY `
                                -Transform $actionTransform
                        }
                        Write-Output (('playthrough commander retreat: ' +
                            'unit=0 from={1},{2} toward={3},{4}') -f
                            $unit, [int] $nativeRange.StartX,
                            [int] $nativeRange.StartY, $targetCellX,
                            $targetCellY)
                    }
                }
                $enemyOccupiedCells = @{}
                foreach ($occupancyUnit in $actionLiveUnits) {
                    if ($occupancyUnit.Side -ne 'enemy') { continue }
                    $enemyOccupiedCells[('{0},{1}' -f
                        [int] $occupancyUnit.X,
                        [int] $occupancyUnit.Y)] = $true
                }
                $destinations = @(Get-PlaythroughMoveDestinations `
                    -Positions $positions `
                    -UnitPosition $unitPosition `
                    -TargetPosition $targetPosition `
                    -TargetCellX $targetCellX `
                    -TargetCellY $targetCellY `
                    -ClientWidth $gameClient.Width `
                    -ClientHeight $gameClient.Height `
                    -NativeRange $nativeRange `
                    -MapTransform $actionTransform `
                    -OccupiedCells $actionOccupiedCells `
                    -BlockingCells $enemyOccupiedCells)
                if ($script:playthroughRejectedDestinationUnit -ne $unit) {
                    # Rejections are keyed by screen cell and cleared only on a
                    # real active-round boundary or a completed movement. Do
                    # not discard them merely because the native pre-roll
                    # republishes the same candidate before a click settles.
                    $script:playthroughRejectedDestinationUnit = $unit
                }
                $destinations = @($destinations | Where-Object {
                    -not $script:playthroughRejectedDestinations.ContainsKey(
                        ('{0},{1}' -f $_.X, $_.Y))
                })
                $positionalFrontierSort = $false
                if ($adjacentObjectiveEnabled -and
                        $unit -eq $AdjacentObjectiveActorUnit -and
                        $destinations.Count -gt 0) {
                    # A one-cell friendly queue can make the current cell the
                    # strict terrain-route minimum even though the objective
                    # remains many cells away: every legal escape adds one to
                    # the Manhattan distance. Keeping that local minimum
                    # consumes every round forever, as observed with unit 0 at
                    # 24,6 behind units 1, 7 and 8. Once the objective is not
                    # yet adjacent, require a real frontier move; the existing
                    # backtrack penalty prevents an alternating two-cell loop.
                    $targetIsAdjacent =
                        [Math]::Abs($nativeRange.StartX - $targetCellX) +
                            [Math]::Abs(
                                $nativeRange.StartY - $targetCellY) -eq 1
                    if (-not $targetIsAdjacent) {
                        $positionalFrontierSort = $true
                        $startCellKey = '{0},{1}' -f
                            $nativeRange.StartX, $nativeRange.StartY
                        $startVisitCount = if (
                                $script:playthroughPositionalVisitedCells.
                                    ContainsKey($startCellKey)) {
                            [int] $script:playthroughPositionalVisitedCells[
                                $startCellKey]
                        } else {
                            0
                        }
                        $script:playthroughPositionalVisitedCells[
                            $startCellKey] = [Math]::Min(
                                $startVisitCount + 1, 16)
                        $nonCurrentDestinations = @($destinations |
                            Where-Object { -not $_.IsCurrentCell })
                        if ($nonCurrentDestinations.Count -gt 0) {
                            $destinations = $nonCurrentDestinations
                        }
                    }
                }
                # Follow the live native terrain route before local observed
                # connectivity and straight-line progress. This objective is
                # several turns away and the current range can be a single
                # corridor row; sorting local observations first repeatedly
                # probes the wrong end of that corridor. The native selector
                # remains authoritative and may still reject a stale cell.
                if ($positionalFrontierSort) {
                    # The terrain route includes live-unit occupancy and is
                    # the directional signal. Add a bounded visit-count cost
                    # instead of making unseen cells categorically better:
                    # the latter abandoned the objective for map exploration,
                    # while route cost alone can alternate between two cells
                    # when friendly occupancy shifts by one point each round.
                    $destinations = @($destinations | Sort-Object `
                        @{ Expression = {
                            $visitKey = '{0},{1}' -f
                                [int] $_.CellX, [int] $_.CellY
                            $visitCount = if (
                                    $script:playthroughPositionalVisitedCells.
                                        ContainsKey($visitKey)) {
                                [int] $script:playthroughPositionalVisitedCells[
                                    $visitKey]
                            } else {
                                0
                            }
                            $backtrackPenalty = if (
                                    $null -ne $_.PSObject.Properties[
                                        'BacktrackPenalty']) {
                                [int] $_.BacktrackPenalty
                            } else {
                                0
                            }
                            if ([int] $_.RouteDistance -eq
                                    [int]::MaxValue) {
                                [int]::MaxValue
                            } else {
                                [int] $_.RouteDistance +
                                    [Math]::Min($visitCount, 3) * 2 +
                                    $backtrackPenalty * 8
                            }
                        } }, `
                        RouteDistance, `
                        @{ Expression = {
                            if ($null -ne $_.PSObject.Properties[
                                    'BacktrackPenalty']) {
                                $_.BacktrackPenalty
                            } else { 0 }
                        } }, `
                        @{ Expression = {
                            [Math]::Abs($targetCellY - [int] $_.CellY)
                        } }, `
                        @{ Expression = {
                            [Math]::Abs($targetCellX - [int] $_.CellX)
                        } }, `
                        PathDistance, Score, Priority,
                        CellX, CellY)
                } else {
                    $destinations = @($destinations | Sort-Object `
                        @{ Expression = {
                            if ([int] $_.RouteDistance -eq
                                    [int]::MaxValue) {
                                [int]::MaxValue
                            } elseif ($null -ne $_.PSObject.Properties[
                                    'StallPenalty']) {
                                [int] $_.RouteDistance +
                                    [int] $_.StallPenalty +
                                    $(if ($null -ne $_.PSObject.Properties[
                                        'VisitPenalty']) {
                                        [int] $_.VisitPenalty
                                    } else { 0 })
                            } else {
                                [int] $_.RouteDistance
                            }
                        } },
                        { if ($null -ne $_.PSObject.Properties[
                                'StallPenalty']) {
                            $_.StallPenalty
                        } else { 0 } },
                        { if ($null -ne $_.PSObject.Properties[
                                'BacktrackPenalty']) {
                            $_.BacktrackPenalty
                        } else { 0 } },
                        RouteDistance,
                        { if ($null -ne $_.PSObject.Properties[
                                'IsCurrentCell']) {
                            [int] [bool] $_.IsCurrentCell
                        } else { 0 } },
                        PathDistance, Score,
                        { [Math]::Abs($_.X - $unitPosition.X) +
                            [Math]::Abs($_.Y - $unitPosition.Y) }, X, Y)
                }
                Write-Output (('playthrough move plan: unit={0} start={1},{2} ' +
                    'target={3} target-pos={4},{5} destinations={6} ' +
                    'budget={7} native-range-cells={8}') -f
                    $unit, $unitPosition.X, $unitPosition.Y, $targetUnit,
                    $targetPosition.X, $targetPosition.Y,
                    $destinations.Count, $movementBudget,
                    $(if ($null -eq $nativeRange) { -1 } else {
                        $nativeRange.Cells.Count
                    }))
                if ($destinations.Count -gt 0) {
                    $previewDestinations = @($destinations |
                        Select-Object -First 6 |
                        ForEach-Object {
                            '{0},{1},c={2},{3},v={4},rd={5},pd={6}' -f
                                $_.X, $_.Y, $_.CellX, $_.CellY,
                                $(if ($script:playthroughPositionalVisitedCells.
                                        ContainsKey(('{0},{1}' -f
                                            [int] $_.CellX,
                                            [int] $_.CellY))) {
                                    [int] $script:playthroughPositionalVisitedCells[
                                        ('{0},{1}' -f [int] $_.CellX,
                                            [int] $_.CellY)]
                                } else { '0' }),
                                $_.RouteDistance, $_.PathDistance
                        })
                    Write-Output (('playthrough first destinations: {0}') -f
                        ($previewDestinations -join '; '))
                }

                $moved = $false
                $restartMovementPlan = $false
                foreach ($destination in $destinations) {
                    Write-Output (('playthrough destination click: unit={0} ' +
                        'x={1} y={2}') -f $unit, $destination.X,
                        $destination.Y)
                    $destinationActionEndPattern =
                        ('(?m)^battle-unit-action end unit={0}\b') -f $unit
                    $destinationActionEndBefore =
                        Get-CumulativeTraceMatchCount `
                            -TraceText (Get-RuntimeTraceText) `
                            -Pattern $destinationActionEndPattern
                    $destinationResult = Invoke-PlaythroughDestination `
                            -X $destination.X -Y $destination.Y -Unit $unit `
                            -AllowSelfCell:([bool] $destination.IsCurrentCell)
                    if ($null -eq $destinationResult) {
                        # A stale/partial render snapshot can omit a unit that
                        # still occupies this cell. The native click then opens
                        # that unit's information dialog instead of selecting a
                        # destination. Remember the rejection before closing the
                        # dialog so the next pass advances to another cell
                        # instead of clicking the same blocker forever.
                        $script:playthroughRejectedDestinations[
                            ('{0},{1}' -f $destination.X,
                                $destination.Y)] = $true
                        Write-Output (('playthrough destination interrupted: ' +
                            'unit={0} x={1} y={2}') -f $unit,
                            $destination.X, $destination.Y)
                        $moved = $null
                        break
                    }
                    if ($destinationResult) {
                        $moved = $true
                        $playthroughUnitMoved = $true
                        $script:playthroughRealDisplacement =
                            -not [bool] $destination.IsCurrentCell
                        if ($adjacentObjectiveEnabled -and
                                [int] $unit -eq
                                    $AdjacentObjectiveActorUnit) {
                            $playthroughPositionalActorActedRound =
                                $playthroughRounds
                        }
                        if ($null -ne $destination.PSObject.Properties[
                                'CellX'] -and
                                $null -ne $destination.PSObject.Properties[
                                    'CellY']) {
                            $script:playthroughLastMapCellByUnit[
                                [int] $unit] = '{0},{1}' -f
                                    $destination.CellX, $destination.CellY
                        }
                        $script:playthroughRejectedDestinations.Clear()
                        break
                    }
                    $script:playthroughRejectedDestinations[
                        ('{0},{1}' -f $destination.X, $destination.Y)] = $true
                    Write-Output (('playthrough destination rejected: ' +
                        'unit={0} x={1} y={2}') -f $unit,
                        $destination.X, $destination.Y)
                    # result=0 and battle-unit-action-end are published just
                    # after the selector tears down its mouse state. The trace
                    # poll that observed the rejection can therefore return
                    # before either record is visible. Sending the next click
                    # immediately races the native message-reset and aborts the
                    # harness. Wait for this action's end before deciding
                    # whether the selection loop is still usable.
                    $destinationSettleDeadline = (Get-Date).AddSeconds(3)
                    do {
                        Start-Sleep -Milliseconds 25
                        $destinationActionEndAfter =
                            Get-CumulativeTraceMatchCount `
                                -TraceText (Get-RuntimeTraceText) `
                                -Pattern $destinationActionEndPattern
                        if ($destinationActionEndAfter -gt
                                $destinationActionEndBefore) {
                            $script:playthroughTargetSelectionEnded = $true
                            break
                        }
                    } while ((Get-Date) -lt $destinationSettleDeadline)
                    if ($script:playthroughTargetSelectionEnded) {
                        # The rejected click returned the game to its map loop.
                        # Rebuild the live transform/range before trying another
                        # cell instead of sending clicks with no selector owner.
                        Write-Output (('playthrough target selection ended; ' +
                            'rebuilding movement plan for unit={0}') -f $unit)
                        $restartMovementPlan = $true
                        break
                    }
                }
                if ($restartMovementPlan) {
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                if ($null -eq $moved) {
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 250
                    continue
                }
                if (-not $moved) {
                    # A rejected native click can adjust the camera before the
                    # selection loop resumes. Refresh the sprite-to-screen
                    # mapping so the guaranteed current-cell click remains at
                    # the unit's actual location in the current viewport.
                    $currentPositions = Get-LatestRenderedUnitPositions
                    if ($currentPositions.ContainsKey($unit)) {
                        $unitPosition = $currentPositions[$unit]
                    }
                    Write-Output (('playthrough movement exhausted: unit={0} ' +
                        'current={1},{2}; confirming the current cell') -f
                        $unit, $unitPosition.X, $unitPosition.Y)
                    # Rejected destination probes can leave the native target
                    # selector without a selected active-round unit. Re-enter
                    # the real hover-then-click path before confirming the
                    # current cell; a bare click is not sufficient in this
                    # state and leaves the acceptance driver waiting forever.
                    $reactivated = Start-PlaythroughUnitAction `
                        -Unit $unit `
                        -X $unitPosition.X `
                        -Y $unitPosition.Y `
                        -Attempts 2 `
                        -SkipRoundReadyWait
                    if ($null -eq $reactivated) {
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if (-not $reactivated) {
                        if ((Get-GameWindows) -match
                                'id=1287 class=Button .* visible=True') {
                            Start-Sleep -Milliseconds 250
                            continue
                        }
                        throw ('unit={0} could not re-enter native target ' +
                            'selection at its current cell' -f $unit)
                    }
                    $unitPosition = [pscustomobject] @{
                        X = [int] $reactivated.X
                        Y = [int] $reactivated.Y
                    }
                    $currentDestinationResult = Invoke-PlaythroughDestination `
                            -X $unitPosition.X `
                            -Y $unitPosition.Y `
                            -Unit $unit `
                            -AllowSelfCell
                    if ($null -eq $currentDestinationResult) {
                        ++$playthroughActions
                        Start-Sleep -Milliseconds 250
                        continue
                    }
                    if (-not $currentDestinationResult) {
                        throw ('playthrough could not find a native-reachable ' +
                            'move destination or confirm the current cell')
                    }
                    if ($null -ne $nativeRange) {
                        $script:playthroughLastMapCellByUnit[[int] $unit] =
                            '{0},{1}' -f $nativeRange.StartX,
                                $nativeRange.StartY
                    }
                    if ($adjacentObjectiveEnabled -and
                            [int] $unit -eq $AdjacentObjectiveActorUnit) {
                        $playthroughPositionalActorActedRound =
                            $playthroughRounds
                    }
                    $playthroughUnitMoved = $true
                    ++$playthroughActions
                    Start-Sleep -Milliseconds 300
                    continue
                }
                ++$playthroughActions
                Start-Sleep -Milliseconds 400
            }
            Complete-AcceptancePhase -Name 'battle'

            if ($playthroughCheckpointEvidence -and
                    $CapturePlaythroughCheckpointOnly) {
                $playthroughEvidence = [ordered] @{
                    scenario = if ($ExerciseLoadedBattle) {
                        'loaded-save'
                    } else {
                        0
                    }
                    checkpoint = 'playthrough-round'
                    checkpointRound = $playthroughRounds
                    playthroughCheckpoint = $playthroughCheckpointEvidence
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('playthrough checkpoint captured: round={0} ' +
                    'actions={1} attacks={2} native-directory={3}') -f
                    $playthroughRounds, $playthroughActions,
                    $playthroughAttacks.Count,
                    $playthroughCheckpointEvidence.nativeDirectory)
            } elseif ($CaptureVictoryEdgeCheckpointOnly) {
                if (-not $victoryEdgeCheckpointCaptured -or
                        $null -eq $victoryEdgeCheckpointEvidence) {
                    throw ('victory-edge checkpoint was not captured before ' +
                        'the playthrough deadline')
                }
                $playthroughEvidence = [ordered] @{
                    scenario = 0
                    checkpoint = 'victory-edge'
                    victoryEdgeCheckpoint = $victoryEdgeCheckpointEvidence
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('victory-edge checkpoint captured: ' +
                    'actions={0} attacks={1} remaining={2} native-directory={3}') -f
                    $playthroughActions, $playthroughAttacks.Count,
                    ($victoryEdgeCheckpointEvidence.remainingObjectiveUnits -join ','),
                    $victoryEdgeCheckpointEvidence.nativeDirectory)
            } elseif ($enemyMovementCheckpointCaptured -and
                    $CaptureEnemyMovementCheckpointOnly) {
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'enemy-movement'
                    enemyMovementCheckpoint =
                        $enemyMovementCheckpointEvidence
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('enemy movement capture checkpoint: ' +
                    'rounds={0} actions={1} attacks={2}') -f
                    $playthroughRounds, $playthroughActions,
                    $playthroughAttacks.Count)
            } elseif ($CaptureLoadedAttackCheckpoint) {
                if (-not $loadedAttackCheckpointCaptured -or
                        $null -eq $loadedAttackCheckpointEvidence) {
                    throw ('loaded attack checkpoint was not captured before ' +
                        'the playthrough deadline')
                }
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'attack-ready'
                    loadedAttackCheckpoint = $loadedAttackCheckpointEvidence
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('attack-ready checkpoint captured: ' +
                    'rounds={0} actions={1} native-directory={2}') -f
                    $playthroughRounds, $playthroughActions,
                    $loadedAttackCheckpointEvidence.nativeDirectory)
            } elseif ($LoadedBattleAttackOnly) {
                if ($playthroughAttacks.Count -eq 0) {
                    throw 'loaded battle attack gate completed no real attack'
                }
                $attack = $playthroughAttacks[
                    $playthroughAttacks.Count - 1]
                $playthroughEvidence = [ordered] @{
                    scenario = 'loaded-save'
                    checkpoint = 'single-attack'
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    attack = [ordered] @{
                        attacker = $attack.Attacker
                        target = $attack.Target
                        targetX = $attack.X
                        targetY = $attack.Y
                        hpBefore = $attack.Before
                        hpAfter = $attack.After
                        settlementSeconds = $attack.SettlementSeconds
                    }
                    inputRestored = $true
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                Write-Output (('single attack checkpoint: attacker={0} ' +
                    'target={1} HP={2}->{3}') -f $attack.Attacker,
                    $attack.Target, $attack.Before, $attack.After)
            } else {
            if ($null -eq $playthroughTerminalState) {
                throw ('first scenario did not reach a native victory/failure ' +
                    'terminal state within {0} seconds; attacks={1} actions={2}' -f
                    $PlaythroughTimeoutSeconds, $playthroughAttacks.Count,
                    $playthroughActions)
            }
            $remainingEnemies = @($enemyUnits | Where-Object {
                (Get-LatestRenderedUnitPositions).ContainsKey($_)
            })
            if ($playthroughAttacks.Count -lt 1) {
                throw 'playthrough completed without a real attack'
            }
            $finalStatuses = Get-LatestUnitStatuses
            $finalRenderedPositions = Get-LatestRenderedUnitPositions
            $finalLiveRoster = @(Get-LiveBattleUnitRoster)
            $nativeBattleEndedForObjectives =
                ($playthroughTerminalState -eq 5) -or
                ($playthroughTerminalState -eq 2 -and
                    $playthroughPostEncounterCompleted)
            $defeatedObjectiveUnits = @($objectiveUnitSlots | Where-Object {
                $objectiveUnit = [int] $_
                $driverDefeated = $script:playthroughDefeatedEnemies.Contains(
                    $objectiveUnit)
                $zeroHpAttack = @($playthroughAttacks | Where-Object {
                    [int] $_.Target -eq $objectiveUnit -and
                        [int] $_.After -eq 0
                }).Count -gt 0
                $recordSnapshot = $finalStatuses[$objectiveUnit]
                $recordHpZero = $null -ne $recordSnapshot -and
                    $null -ne $recordSnapshot.PSObject.Properties['Hp'] -and
                    [int] $recordSnapshot.Hp -le 0
                # Native scenarios may retreat a named commander once its
                # scripted condition is met. After an authoritative native
                # victory/post-encounter return, an objective that is no
                # longer live and no longer rendered on the battlefield has
                # left the battle even when its last observed HP was nonzero.
                $retiredAtNativeEnd = $nativeBattleEndedForObjectives -and
                    -not $finalRenderedPositions.ContainsKey($objectiveUnit) -and
                    -not (@($finalLiveRoster | Where-Object {
                        [int] $_.Unit -eq $objectiveUnit
                    }).Count -gt 0)
                $driverDefeated -or $zeroHpAttack -or $recordHpZero -or
                    $retiredAtNativeEnd
            })
            $missingObjectiveUnits = @($objectiveUnitSlots |
                Where-Object { $defeatedObjectiveUnits -notcontains [int] $_ })
            $terminalEvent = if ($playthroughTerminalEvidence -match
                    'event=(?<event>[^\s]+)') {
                $Matches['event']
            } else {
                ''
            }
            $nativeVictory = $playthroughTerminalState -eq 5 -and
                $terminalEvent -eq 'state-five-return'
            $postEncounterBoundary = $playthroughTerminalState -eq 2 -and
                $terminalEvent -eq 'return' -and
                $playthroughPostEncounterCompleted
            $nativeTerminalAccepted = $nativeVictory -or
                $postEncounterBoundary
            $adjacentObjectiveSatisfied = $adjacentObjectiveEnabled -and
                $adjacentObjectiveReached
            $objectivesSatisfied = $missingObjectiveUnits.Count -eq 0 -or
                $adjacentObjectiveSatisfied
            $failureKind = if ($playthroughTerminalState -eq 3) {
                'native-terminal-not-victory'
            } elseif (-not $nativeTerminalAccepted) {
                'native-victory-boundary-missing'
            } elseif (-not $objectivesSatisfied) {
                'objective-not-defeated'
            } else {
                ''
            }
            if (-not [string]::IsNullOrEmpty($failureKind)) {
                $failureMessage = if ($failureKind -eq
                        'native-victory-boundary-missing') {
                    ('battle never reached an authoritative native victory ' +
                        'or complete post-encounter return: event={0} ' +
                        'state={1}; ' +
                        'objective-missing={2}' -f
                        $terminalEvent, $playthroughTerminalState,
                        ($missingObjectiveUnits -join ','))
                } elseif ($failureKind -eq
                        'native-terminal-not-victory') {
                    ('battle ended in a non-victory native terminal: ' +
                        'event={0} state={1}; objective-missing={2}' -f
                        $terminalEvent, $playthroughTerminalState,
                        ($missingObjectiveUnits -join ','))
                } else {
                    ('native post-encounter boundary was reached without ' +
                        'defeating objective units: {0}; attacks={1}' -f
                        ($missingObjectiveUnits -join ','),
                        $playthroughAttacks.Count)
                }
                $finalStatusEvidence = @($finalStatuses.Keys |
                    Sort-Object | ForEach-Object {
                        $snapshot = $finalStatuses[$_]
                        [ordered] @{
                            unit = [int] $_
                            hp = $snapshot.Hp
                            resource = $snapshot.Resource
                            status = $snapshot.Status
                            flags = $snapshot.Flags
                            complete = $snapshot.Complete
                        }
                    })
                $failureRecord = [ordered] @{
                    schemaVersion = 1
                    suite = 'code-only-runtime'
                    result = 'fail'
                    failureKind = $failureKind
                    failureMessage = $failureMessage
                    recordedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                    elapsedSeconds = [Math]::Round(
                        ((Get-Date) - $acceptanceStartedAt).TotalSeconds, 3)
                    sourceRevision =
                        (& git -C $root rev-parse HEAD | Out-String).Trim()
                    terminalState = $playthroughTerminalState
                    terminalEvent = $terminalEvent
                    terminalEvidence = $playthroughTerminalEvidence
                    phaseSeconds = $script:acceptancePhaseSeconds
                    objectiveUnits = @($objectiveUnitSlots)
                    defeatedObjectiveUnits = @($defeatedObjectiveUnits)
                    missingObjectiveUnits = @($missingObjectiveUnits)
                    roundTransitions = $playthroughRounds
                    playerActions = $playthroughActions
                    attackCount = $playthroughAttacks.Count
                    attackAttempts = $playthroughAttackAttempts
                    nativeMisses = $playthroughNativeMisses
                    attacks = @($playthroughAttacks | ForEach-Object {
                        [ordered] @{
                            attacker = $_.Attacker
                            target = $_.Target
                            targetX = $_.X
                            targetY = $_.Y
                            hpBefore = $_.Before
                            hpAfter = $_.After
                            settlementSeconds = $_.SettlementSeconds
                        }
                    })
                    unitStatuses = $finalStatusEvidence
                    remainingRenderedEnemies = @($remainingEnemies)
                    battleCheckpoint = $battleCheckpointEvidence
                    enemyMovementCheckpoint =
                        $enemyMovementCheckpointEvidence
                    traceFile = $tracePath
                    # The game process owns the stderr trace until the outer
                    # finally block stops it. Open the evidence file with
                    # read/write sharing instead of asking Get-FileHash for an
                    # exclusive read that loses the real terminal evidence.
                    traceSha256 = Get-ReadableFileSha256 -Path $tracePath
                    startedAtUtc =
                        $playthroughStarted.ToUniversalTime().ToString('o')
                    finishedAtUtc =
                        (Get-Date).ToUniversalTime().ToString('o')
                }
                $failureEvidencePath =
                    Write-AcceptanceEvidence `
                        -EvidencePath $EvidenceOutput `
                        -EvidenceDocument $failureRecord
                if ($null -ne $failureEvidencePath) {
                    $failureEvidenceWritten = $true
                    Write-Output (('failure evidence: {0}') -f
                        $failureEvidencePath)
                }
                throw $failureMessage
            }
            $playthroughEvidence = [ordered] @{
                scenario = if ($EvidenceScenarioIndex -ge 0) {
                    $EvidenceScenarioIndex
                } elseif ($ExerciseLoadedBattle) {
                    'loaded-save'
                } else {
                    0
                }
                acceptanceScope = if ($LoadedBattleVictoryBoundaryOnly) {
                    'battle-victory-boundary'
                } else {
                    'full-terminal'
                }
                postbattleUiValidated =
                    -not [bool] $LoadedBattleVictoryBoundaryOnly
                terminalState = $playthroughTerminalState
                terminalEvent = $terminalEvent
                terminalEvidence = $playthroughTerminalEvidence
                postEncounterCompleted =
                    [bool] $playthroughPostEncounterCompleted
                phaseSeconds = $script:acceptancePhaseSeconds
                objectiveUnits = @($objectiveUnitSlots)
                defeatedObjectiveUnits = @($defeatedObjectiveUnits)
                adjacentObjective = if ($adjacentObjectiveEnabled) {
                    [ordered] @{
                        actorUnit = $AdjacentObjectiveActorUnit
                        targetUnit = $AdjacentObjectiveTargetUnit
                        reached = [bool] $adjacentObjectiveReached
                    }
                } else {
                    $null
                }
                objectivesSatisfied = [bool] $objectivesSatisfied
                roundTransitions = $playthroughRounds
                playerActions = $playthroughActions
                attackCount = $playthroughAttacks.Count
                attackAttempts = $playthroughAttackAttempts
                nativeMisses = $playthroughNativeMisses
                attacks = @($playthroughAttacks | ForEach-Object {
                    [ordered] @{
                        attacker = $_.Attacker
                        target = $_.Target
                        targetX = $_.X
                        targetY = $_.Y
                        hpBefore = $_.Before
                        hpAfter = $_.After
                        settlementSeconds = $_.SettlementSeconds
                    }
                })
                remainingRenderedEnemies = @($remainingEnemies)
                battleCheckpoint = $battleCheckpointEvidence
                enemyMovementCheckpoint =
                    $enemyMovementCheckpointEvidence
                startedAtUtc = $playthroughStarted.ToUniversalTime().ToString('o')
                finishedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
            }
            Write-Output (('scenario playthrough checkpoint: state={0} ' +
                'attacks={1} actions={2}') -f $playthroughTerminalState,
                $playthroughAttacks.Count, $playthroughActions)
            }
            }
        } elseif ($ExerciseUnitAction) {
            $unitActionWindows = Get-GameWindows
            if ($unitActionWindows -notmatch
                    'id=1291 class=Button .* visible=True') {
                # A battle round begins in unit-selection mode. Open the menu
                # by clicking an actual friendly sprite rendered by the native
                # map routine; an action menu on entry would bypass this path.
                $initialRenderDeadline = (Get-Date).AddSeconds(30)
                do {
                    $initialSelectionTrace = [string] (Get-RuntimeTraceText)
                    $initialRenderMatches = [regex]::Matches(
                        $initialSelectionTrace,
                        '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                        'unit=(?<unit>\d+)\r?$')
                    if ($initialRenderMatches.Count -ne 0) { break }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $initialRenderDeadline)
                $initialRenderMatches = [regex]::Matches(
                    $initialSelectionTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                $initialPositions = @{}
                foreach ($renderMatch in $initialRenderMatches) {
                    $initialPositions[
                        [int] $renderMatch.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $renderMatch.Groups['x'].Value
                            Y = [int] $renderMatch.Groups['y'].Value
                        }
                }
                $initialActionUnit = -1
                foreach ($friendlyUnit in @(0, 15, 16, 17, 21, 22)) {
                    if (-not $initialPositions.ContainsKey($friendlyUnit)) {
                        continue
                    }
                    $friendlyPosition = $initialPositions[$friendlyUnit]
                    Invoke-StoryMouseClick `
                        -X $friendlyPosition.X -Y $friendlyPosition.Y
                    $initialMenuDeadline = (Get-Date).AddSeconds(12)
                    do {
                        Start-Sleep -Milliseconds 100
                        $unitActionWindows = Get-GameWindows
                        if ($unitActionWindows -match
                                'id=1291 class=Button .* visible=True') {
                            $initialActionUnit = $friendlyUnit
                            break
                        }
                    } while ((Get-Date) -lt $initialMenuDeadline)
                    if ($initialActionUnit -ne -1) { break }
                }
                if ($initialActionUnit -eq -1) {
                    throw 'initial friendly unit did not open the native action menu'
                }
                Write-Output (('initial unit action checkpoint: menu opened for ' +
                    'unit={0}') -f $initialActionUnit)
            }
            if ($env:CAOCAO_GATE_DUMP_ACTION_MENU) {
                Write-Output '--- INITIAL UNIT ACTION WINDOWS ---'
                Write-Output $unitActionWindows
            }

            # The menu is a child dialog owned by the main window. Click the
            # actual native wait button so the check covers message routing and
            # command execution rather than sending a synthetic WM_COMMAND.
            $unitActionPosition = ((10 -band 0xffff) -shl 16) -bor
                (40 -band 0xffff)
            $unitActionTraceBefore = Get-RuntimeTraceText
            $unitActionHoverBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore `
                -Pattern 'hover-wait phase=begin'
            $unitActionRenderBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore -Pattern 'render-map-unit '
            $unitActionSequenceBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore -Pattern 'sequence-command code='
            $unitCandidateCountBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore `
                -Pattern 'battle-active-candidate-count value='
            $unitRoundTransitionBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore `
                -Pattern 'battle-round-transition begin'
            $unitRoundTransitionEndBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore `
                -Pattern 'battle-round-transition end result='
            $unitActionEndBefore = Get-CumulativeTraceMatchCount `
                -TraceText $unitActionTraceBefore `
                -Pattern ('battle-unit-action end unit=(?<unit>\d+) ' +
                    'result=(?<result>\d+)')
            $unitActionLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 1291 `
                -WindowMatchControlId 1287 `
                -LParam $unitActionPosition `
                -LeftClick `
                -Post `
                -Activate)
            if (-not ($unitActionLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('unit wait action failed: ' +
                    ($unitActionLines -join '; '))
            }

            $unitActionDeadline = (Get-Date).AddSeconds(30)
            $unitActionMenuDismissed = $false
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited while applying the native wait action'
                }
                Start-Sleep -Milliseconds 100
                $unitActionWindows = Get-GameWindows
                if ($unitActionWindows -notmatch
                        'id=1287 class=Button .* visible=True') {
                    $unitActionMenuDismissed = $true
                    break
                }
            } while ((Get-Date) -lt $unitActionDeadline)
            if (-not $unitActionMenuDismissed) {
                throw 'native wait action did not dismiss the unit action menu'
            }

            $unitResumeDeadline = (Get-Date).AddSeconds(15)
            $unitActionResumed = $false
            do {
                $unitActionTraceAfter = Get-RuntimeTraceText
                $unitActionHoverAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $unitActionTraceAfter `
                    -Pattern 'hover-wait phase=begin'
                $unitActionRenderAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $unitActionTraceAfter -Pattern 'render-map-unit '
                $unitActionSequenceAfter = Get-CumulativeTraceMatchCount `
                    -TraceText $unitActionTraceAfter `
                    -Pattern 'sequence-command code='
                $unitActionResumed =
                    $unitActionHoverAfter -gt $unitActionHoverBefore -or
                    $unitActionRenderAfter -gt $unitActionRenderBefore -or
                    $unitActionSequenceAfter -gt $unitActionSequenceBefore
                if ($unitActionResumed) { break }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $unitResumeDeadline)
            if (-not $unitActionResumed) {
                throw 'native wait action did not resume the battle input loop'
            }
            if ($unitActionTraceAfter -match 'native-exception ') {
                throw 'unit action trace contains a native exception'
            }
            $unitActionWindows = Get-GameWindows
            if ($unitActionWindows -notmatch
                    'id=113 class=ToolbarWindow32 .* visible=True') {
                throw 'unit action did not return to the battle toolbar state'
            }
            Write-Output 'unit action checkpoint: native wait command accepted'

            # The final story click can open a unit menu before the recovered
            # battle loop receives control. Dismissing that menu is not a unit
            # action. Re-select a friendly map unit after the loop is active
            # and require the recovered action function to return one.
            $freshActionSucceeded = $false
            $freshActionTrace = Get-RuntimeTraceText
            $freshActionEndMatches = @([regex]::Matches(
                $freshActionTrace,
                'battle-unit-action end unit=(?<unit>\d+) ' +
                'result=(?<result>\d+)'))
            if ($freshActionEndMatches.Count -gt $unitActionEndBefore) {
                $freshResult = [int] $freshActionEndMatches[
                    $freshActionEndMatches.Count - 1].Groups['result'].Value
                $freshActionSucceeded = $freshResult -eq 1
            } else {
                $freshPositions = @{}
                $freshRenderMatches = [regex]::Matches(
                    $freshActionTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                foreach ($match in $freshRenderMatches) {
                    $freshPositions[[int] $match.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $match.Groups['x'].Value
                            Y = [int] $match.Groups['y'].Value
                        }
                }

                foreach ($freshUnit in @(0, 15, 16, 17, 21, 22)) {
                    if (-not $freshPositions.ContainsKey($freshUnit)) {
                        continue
                    }
                    $freshActionBeginBefore = Get-CumulativeTraceMatchCount `
                        -TraceText (Get-RuntimeTraceText) `
                        -Pattern 'battle-unit-action begin unit=' `
                        -Key 'battle-unit-action-begin'
                    $freshPosition = $freshPositions[$freshUnit]
                    Invoke-StoryMouseClick `
                        -X $freshPosition.X -Y $freshPosition.Y

                    $freshMenuDeadline = (Get-Date).AddSeconds(12)
                    $freshMenuVisible = $false
                    $freshBeginObserved = $false
                    do {
                        Start-Sleep -Milliseconds 100
                        $freshActionTrace = Get-RuntimeTraceText
                        $freshBeginCount = Get-CumulativeTraceMatchCount `
                            -TraceText $freshActionTrace `
                            -Pattern 'battle-unit-action begin unit=' `
                            -Key 'battle-unit-action-begin'
                        $freshBeginObserved = $freshBeginCount -gt
                            $freshActionBeginBefore
                        $freshWindows = Get-GameWindows
                        $freshMenuVisible = $freshWindows -match
                            'id=1287 class=Button .* visible=True'
                        if ($freshMenuVisible -or $freshBeginObserved) {
                            break
                        }
                    } while ((Get-Date) -lt $freshMenuDeadline)
                    if (-not $freshBeginObserved -and -not $freshMenuVisible) {
                        continue
                    }

                    if ($freshMenuVisible) {
                        $freshWaitLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 1291 `
                            -WindowMatchControlId 1287 `
                            -LParam $unitActionPosition `
                            -LeftClick `
                            -Post `
                            -Activate)
                        if (-not ($freshWaitLines |
                                Where-Object { "$_" -eq 'sent' })) {
                            throw ('fresh unit wait action failed: ' +
                                ($freshWaitLines -join '; '))
                        }
                    }

                    $freshActionResultDeadline = (Get-Date).AddSeconds(15)
                    do {
                        Start-Sleep -Milliseconds 100
                        $freshActionTrace = Get-RuntimeTraceText
                        $freshActionEndMatches = @([regex]::Matches(
                            $freshActionTrace,
                            'battle-unit-action end unit=(?<unit>\d+) ' +
                            'result=(?<result>\d+)'))
                        if ($freshActionEndMatches.Count -gt
                                $unitActionEndBefore) {
                            $freshResult = [int] $freshActionEndMatches[
                                $freshActionEndMatches.Count - 1].
                                Groups['result'].Value
                            $freshActionSucceeded = $freshResult -eq 1
                            break
                        }
                    } while ((Get-Date) -lt $freshActionResultDeadline)
                    if ($freshActionSucceeded -or
                            $freshActionEndMatches.Count -gt
                                $unitActionEndBefore) {
                        Write-Output (('fresh unit action checkpoint: ' +
                            'unit={0} result={1}') -f
                            $freshUnit, $freshResult)
                        break
                    }
                }
            }
            if (-not $freshActionSucceeded) {
                $freshActionTrace = Get-RuntimeTraceText
                if ($freshActionTrace -match 'battle-unit-action end unit=\d+ result=0') {
                    throw 'fresh friendly unit action returned zero'
                }
                throw 'fresh friendly unit action did not enter the recovered routine'
            }

            # The recovered round loop must still expose another unspent
            # friendly unit after the first action. Select it through the real
            # map control and require a fresh native action menu to appear.
            $candidateDeadline = (Get-Date).AddSeconds(20)
            $candidateTrace = ''
            $candidateMatches = @()
            $candidateCountMatches = @()
            do {
                $candidateTrace = Get-RuntimeTraceText
                $candidateMatches = @([regex]::Matches(
                    $candidateTrace,
                    '(?m)^battle-active-candidate unit=(?<unit>\d+) ' +
                    'x=(?<x>\d+) y=(?<y>\d+)\r?$'))
                $candidateCountMatches = @([regex]::Matches(
                    $candidateTrace,
                    'battle-active-candidate-count value=(?<count>\d+)'))
                if ($candidateCountMatches.Count -gt
                        $unitCandidateCountBefore) {
                    break
                }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $candidateDeadline)
            if ($candidateCountMatches.Count -le $unitCandidateCountBefore) {
                throw 'battle did not resume the next unit selection phase'
            }
            $activeCandidateCount = [int] $candidateCountMatches[
                $candidateCountMatches.Count - 1].Groups['count'].Value

            if ($activeCandidateCount -eq 0) {
                $roundDeadline = (Get-Date).AddSeconds(40)
                $roundCompleted = $false
                $roundClicks = 0
                $nextRoundClick = Get-Date
                $roundSidePhaseOnePattern =
                    '(?m)^battle-side-round phase=1\r?$'
                $roundSideEndPattern =
                    '(?m)^battle-side-round end state=\d+\r?$'
                $roundNextActivePattern =
                    '(?m)^battle-active-round enter\r?$'
                $roundTraceBefore = Get-RuntimeTraceText
                $roundSidePhaseOneBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $roundTraceBefore `
                    -Pattern $roundSidePhaseOnePattern `
                    -Key 'battle-side-phase-one'
                $roundSideEndBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $roundTraceBefore `
                    -Pattern $roundSideEndPattern -Key 'battle-side-end'
                $roundNextActiveBefore = Get-CumulativeTraceMatchCount `
                    -TraceText $roundTraceBefore `
                    -Pattern $roundNextActivePattern `
                    -Key 'battle-active-round-enter'
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited during the battle round transition'
                    }
                    $roundTrace = Get-RuntimeTraceText
                    $roundBeginCount = Get-CumulativeTraceMatchCount `
                        -TraceText $roundTrace `
                        -Pattern 'battle-round-transition begin' `
                        -Key 'battle-round-transition-begin'
                    $roundEndCount = Get-CumulativeTraceMatchCount `
                        -TraceText $roundTrace `
                        -Pattern 'battle-round-transition end result=' `
                        -Key 'battle-round-transition-end'
                    if ($roundEndCount -gt $unitRoundTransitionEndBefore) {
                        $roundCompleted = $true
                        break
                    }
                    if ($roundBeginCount -gt $unitRoundTransitionBefore -and
                            (Get-Date) -ge $nextRoundClick -and
                            $roundClicks -lt 20) {
                        Invoke-StoryMouseClick
                        ++$roundClicks
                        $nextRoundClick = (Get-Date).AddSeconds(1)
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $roundDeadline)
                if (-not $roundCompleted) {
                    throw 'battle round transition did not complete'
                }
                Write-Output (('battle round checkpoint: transition completed ' +
                    'after friendly candidates reached zero; clicks={0}') -f
                    $roundClicks)

                $roundSidePhaseOneDeadline = (Get-Date).AddSeconds(45)
                $roundSidePhaseOneCount = $roundSidePhaseOneBefore
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited before the enemy battle phase started'
                    }
                    $roundSideTrace = Get-RuntimeTraceText
                    $roundSidePhaseOneCount =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $roundSideTrace `
                            -Pattern $roundSidePhaseOnePattern `
                            -Key 'battle-side-phase-one'
                    if ($roundSidePhaseOneCount -gt
                            $roundSidePhaseOneBefore) {
                        break
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $roundSidePhaseOneDeadline)
                if ($roundSidePhaseOneCount -le $roundSidePhaseOneBefore) {
                    throw 'battle did not enter the enemy side phase after the round transition'
                }
                Write-Output 'battle enemy phase checkpoint: native phase 1 started'

                $nextFriendlyRoundDeadline = (Get-Date).AddSeconds(45)
                $roundSideEndCount = $roundSideEndBefore
                $roundNextActiveCount = $roundNextActiveBefore
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited before the next friendly battle round started'
                    }
                    $nextFriendlyRoundTrace = Get-RuntimeTraceText
                    $roundSideEndCount = Get-CumulativeTraceMatchCount `
                        -TraceText $nextFriendlyRoundTrace `
                        -Pattern $roundSideEndPattern `
                        -Key 'battle-side-end'
                    $roundNextActiveCount =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $nextFriendlyRoundTrace `
                            -Pattern $roundNextActivePattern `
                            -Key 'battle-active-round-enter'
                    if ($roundSideEndCount -gt $roundSideEndBefore -and
                            $roundNextActiveCount -gt $roundNextActiveBefore) {
                        break
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $nextFriendlyRoundDeadline)
                if ($roundSideEndCount -le $roundSideEndBefore) {
                    throw 'enemy side phase did not complete'
                }
                if ($roundNextActiveCount -le $roundNextActiveBefore) {
                    throw 'the next friendly battle round did not start'
                }
                Write-Output 'battle round cycle checkpoint: next friendly round started'

                if ($ExerciseAttack) {
                    # Move the closest friendly unit to an empty orthogonally
                    # adjacent tile, then exercise the real attack button and
                    # enemy target click. The damage trace comes from the
                    # readable attack resolver and records the target's value
                    # before and after the native settlement boundary.
                    $attackTraceBefore = Get-RuntimeTraceText
                    $attackPositions = Get-LatestRenderedUnitPositions

                    $friendlyUnits = @(0, 15, 16, 17, 21, 22)
                    $confusedUnits = @{}
                    $statusSnapshots = [regex]::Matches(
                        $attackTraceBefore,
                        '(?m)^unit-status-snapshot unit=(?<unit>\d+) ' +
                        'hp=(?<hp>\d+) resource=(?<resource>\d+) ' +
                        'status=(?<status>\d+) flags=(?<flags>\d+) ' +
                        'complete=(?<complete>\d+)\r?$')
                    foreach ($snapshot in $statusSnapshots) {
                        $confusedUnits[[int] $snapshot.Groups['unit'].Value] =
                            (([int] $snapshot.Groups['flags'].Value) -band 8) -ne 0
                    }
                    $allEnemyUnits = @(35..72)
                    $enemyUnits = @($allEnemyUnits | Where-Object {
                        -not $confusedUnits.ContainsKey($_) -or
                            -not $confusedUnits[$_]
                    })
                    if ($enemyUnits.Count -eq 0) {
                        $enemyUnits = $allEnemyUnits
                    }
                    $attackCandidates = @()
                    foreach ($attackUnit in $friendlyUnits) {
                        if (-not $attackPositions.ContainsKey($attackUnit)) {
                            continue
                        }
                        $attackStart = $attackPositions[$attackUnit]
                        foreach ($attackEnemy in $enemyUnits) {
                            if (-not $attackPositions.ContainsKey($attackEnemy)) {
                                continue
                            }
                            $enemyPosition = $attackPositions[$attackEnemy]
                            foreach ($destination in @(
                                [pscustomobject] @{
                                    X = $enemyPosition.X
                                    Y = $enemyPosition.Y - 0x30
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X + 0x30
                                    Y = $enemyPosition.Y
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X
                                    Y = $enemyPosition.Y + 0x30
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X - 0x30
                                    Y = $enemyPosition.Y
                                })) {
                                if ($destination.X -lt 0 -or
                                        $destination.Y -lt 0) {
                                    continue
                                }
                                $occupied = $false
                                foreach ($position in $attackPositions.Values) {
                                    if ($position.X -eq $destination.X -and
                                            $position.Y -eq $destination.Y) {
                                        $occupied = $true
                                        break
                                    }
                                }
                                if ($occupied) { continue }
                                $attackCandidates += [pscustomobject] @{
                                    Attacker = $attackUnit
                                    Target = $attackEnemy
                                    StartX = $attackStart.X
                                    StartY = $attackStart.Y
                                    TargetX = $enemyPosition.X
                                    TargetY = $enemyPosition.Y
                                    DestinationX = $destination.X
                                    DestinationY = $destination.Y
                                    AttackerPriority = if ($attackUnit -eq 0) {
                                        0
                                    } else {
                                        1
                                    }
                                    Distance =
                                        [Math]::Abs($attackStart.X - $enemyPosition.X) +
                                        [Math]::Abs($attackStart.Y - $enemyPosition.Y)
                                    MoveDistance =
                                        [Math]::Abs($attackStart.X - $destination.X) +
                                        [Math]::Abs($attackStart.Y - $destination.Y)
                                }
                            }
                        }
                    }
                    $attackCandidates = @($attackCandidates |
                        Sort-Object AttackerPriority, MoveDistance, Distance)
                    if ($attackCandidates.Count -eq 0) {
                        throw 'no friendly unit and enemy target pair was rendered'
                    }

                    # Prefer the main active friendly record, then the cheapest
                    # actual move into attack range. Other rendered friendly
                    # records in this scenario may be status-three allies; the
                    # native state machine correctly rejects those before target
                    # polling. The activation click starts target selection and
                    # the second click performs movement before opening the
                    # post-movement action menu.
                    $attackChoices = @($attackCandidates |
                        Where-Object { $_.Attacker -eq 0 } |
                        Sort-Object MoveDistance, Distance)
                    if ($attackChoices.Count -eq 0) {
                        $attackChoices = @($attackCandidates |
                            Sort-Object AttackerPriority, MoveDistance, Distance)
                    }
                    $attackChoice = @($attackChoices | Select-Object -First 1)
                    $attackUnit = $attackChoice[0].Attacker
                    $attackStart = [pscustomobject] @{
                        X = $attackChoice[0].StartX
                        Y = $attackChoice[0].StartY
                    }
                    $attackDestination = [pscustomobject] @{
                        X = $attackChoice[0].DestinationX
                        Y = $attackChoice[0].DestinationY
                    }
                    $attackTarget = [int] $attackChoice[0].Target
                    $attackEnemyPosition = [pscustomobject] @{
                        X = $attackChoice[0].TargetX
                        Y = $attackChoice[0].TargetY
                    }
                    Write-Output (('attack exercise selected: unit={0} target={1} destination={2},{3}' -f
                        $attackUnit, $attackTarget, $attackDestination.X,
                        $attackDestination.Y))
                    Invoke-StoryMouseClick `
                        -X $attackStart.X `
                        -Y $attackStart.Y `
                        -WaitForMapCursor

                    Start-Sleep -Milliseconds 750
                    $initialAttackWindows = Get-GameWindows
                    if ($initialAttackWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'unit activation click was consumed as a destination before movement'
                    }

                    $attackTraceAfterMove = ''
                    $attackMoved = $false
                    $attackSelectionActive = $true
                    foreach ($candidateAttack in $attackChoices) {
                        if (-not $attackSelectionActive) {
                            Invoke-StoryMouseClick `
                                -X $attackStart.X `
                                -Y $attackStart.Y `
                                -WaitForMapCursor
                            Start-Sleep -Milliseconds 500
                            $attackSelectionActive = $true
                        }

                        $candidateDestination = [pscustomobject] @{
                            X = [int] $candidateAttack.DestinationX
                            Y = [int] $candidateAttack.DestinationY
                        }
                        $attackTargetBeforeMove = ([regex]::Matches(
                            (Get-RuntimeTraceText),
                            'selected-unit-action target-select result=1')).Count
                        $attackFailuresBeforeMove = ([regex]::Matches(
                            (Get-RuntimeTraceText),
                            'selected-unit-action target-select result=0')).Count
                        Invoke-StoryMouseClick `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y `
                            -WaitForMapCursor

                        $attackMenuDeadline = (Get-Date).AddSeconds(5)
                        do {
                            if (-not (Get-Process -Id $gameProcessId `
                                    -ErrorAction SilentlyContinue)) {
                                throw 'game exited while opening the attack action menu'
                            }
                            Start-Sleep -Milliseconds 100
                            $attackTraceAfterMove = Get-RuntimeTraceText
                            $attackTargetAfterMove = ([regex]::Matches(
                                $attackTraceAfterMove,
                                'selected-unit-action target-select result=1')).Count
                            if ($attackTargetAfterMove -gt
                                    $attackTargetBeforeMove) {
                                $attackDestinationRendered = [regex]::IsMatch(
                                    $attackTraceAfterMove,
                                    ('(?m)^render-map-unit x={0} y={1} unit={2}\r?$' -f
                                        $candidateDestination.X,
                                        $candidateDestination.Y,
                                        $attackUnit))
                                $attackWindows = Get-GameWindows
                                if ($attackDestinationRendered -and
                                        $attackWindows -match
                                        'id=1287 class=Button .* visible=True') {
                                    $attackDestination = $candidateDestination
                                    $attackTarget = [int] $candidateAttack.Target
                                    $attackEnemyPosition = [pscustomobject] @{
                                        X = [int] $candidateAttack.TargetX
                                        Y = [int] $candidateAttack.TargetY
                                    }
                                    $attackMoved = $true
                                    break
                                }
                            }
                            $attackFailuresAfterMove = ([regex]::Matches(
                                $attackTraceAfterMove,
                                'selected-unit-action target-select result=0')).Count
                            if ($attackFailuresAfterMove -gt
                                    $attackFailuresBeforeMove) {
                                $attackSelectionActive = $false
                                break
                            }
                        } while ((Get-Date) -lt $attackMenuDeadline)
                        if ($attackMoved) { break }
                    }
                    if (-not $attackMoved) {
                        throw 'friendly unit did not move to its attack position and open the action menu'
                    }

                    $attackInputBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern 'selected-unit-action input=1'
                    $attackSelectionReadyBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern 'unit-action-selection ready unit='
                    $attackAcceptedBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern 'unit-action-selection accepted unit='
                    $attackDamageBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern 'action-panel-attack-damage attacker='
                    $attackRenderBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove -Pattern 'render-map-unit '
                    $attackHoverBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern 'hover-wait phase=begin'
                    $attackBranchBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern ('(?m)^battle-action-branch actor=' +
                            [string] $attackUnit + ' ')
                    $attackTintBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern ('(?m)^battle-action-tint actor=' +
                            [string] $attackUnit + ' ')
                    $attackClassedHoldBefore = Get-CumulativeTraceMatchCount `
                        -TraceText $attackTraceAfterMove `
                        -Pattern ('(?m)^battle-action-classed-hold actor=' +
                            [string] $attackUnit + ' ')

                    $attackActionPosition = ((10 -band 0xffff) -shl 16) -bor
                        (40 -band 0xffff)
                    $attackButtonLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 1287 `
                        -WindowMatchControlId 1287 `
                        -LParam $attackActionPosition `
                        -LeftClick `
                        -Post `
                        -Activate)
                    if (-not ($attackButtonLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('attack action failed: ' +
                            ($attackButtonLines -join '; '))
                    }

                    $attackInputDeadline = (Get-Date).AddSeconds(12)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackInputAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $attackTraceAfterInput `
                            -Pattern 'selected-unit-action input=1'
                        if ($attackInputAfter -gt $attackInputBefore) { break }
                    } while ((Get-Date) -lt $attackInputDeadline)
                    if ($attackInputAfter -le $attackInputBefore) {
                        throw 'native attack button did not enter special action selection'
                    }

                    $attackSelectionDeadline = (Get-Date).AddSeconds(20)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackSelectionReadyAfter =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $attackTraceAfterInput `
                                -Pattern 'unit-action-selection ready unit='
                        if ($attackSelectionReadyAfter -gt
                                $attackSelectionReadyBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackSelectionDeadline)
                    if ($attackSelectionReadyAfter -le
                            $attackSelectionReadyBefore) {
                        throw 'attack target range did not become ready'
                    }

                    $latestSelectionPositions = Get-LatestRenderedUnitPositions
                    $attackTargetChoices = @($enemyUnits |
                        Where-Object { $latestSelectionPositions.ContainsKey($_) } |
                        ForEach-Object {
                            $position = $latestSelectionPositions[$_]
                            [pscustomobject] @{
                                Unit = $_
                                X = $position.X
                                Y = $position.Y
                                Distance =
                                    [Math]::Abs($position.X - $attackDestination.X) +
                                    [Math]::Abs($position.Y - $attackDestination.Y)
                            }
                        } | Sort-Object Distance)
                    $attackAccepted = $false
                    foreach ($targetChoice in $attackTargetChoices) {
                        $attackClicksBefore = Get-CumulativeTraceMatchCount `
                            -TraceText $attackTraceAfterInput `
                            -Pattern 'unit-action-selection click unit='
                        Invoke-StoryMouseClick `
                            -X $targetChoice.X `
                            -Y $targetChoice.Y `
                            -Synchronous `
                            -WaitForMapCursor
                        $attackChoiceDeadline = (Get-Date).AddSeconds(5)
                        do {
                            Start-Sleep -Milliseconds 100
                            $attackTraceAfterInput = Get-RuntimeTraceText
                            $attackClicksAfter = Get-CumulativeTraceMatchCount `
                                -TraceText $attackTraceAfterInput `
                                -Pattern 'unit-action-selection click unit='
                            $attackAcceptedAfter =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText $attackTraceAfterInput `
                                    -Pattern 'unit-action-selection accepted unit='
                            if ($attackClicksAfter -gt $attackClicksBefore) {
                                break
                            }
                        } while ((Get-Date) -lt $attackChoiceDeadline)
                        if ($attackClicksAfter -le $attackClicksBefore) {
                            continue
                        }
                        if ($attackAcceptedAfter -gt $attackAcceptedBefore) {
                            $attackAccepted = $true
                            $attackTarget = [int] $targetChoice.Unit
                            $attackEnemyPosition = [pscustomobject] @{
                                X = $targetChoice.X
                                Y = $targetChoice.Y
                            }
                            break
                        }
                    }
                    if (-not $attackAccepted) {
                        throw 'no rendered enemy target was accepted by attack range selection'
                    }

                    # The native action sequence publishes a fresh hover wait
                    # after accepting the target. Do not send the release while
                    # target selection is still unwinding: the original loop
                    # would consume it as another selection input.
                    $attackHoverDeadline = (Get-Date).AddSeconds(20)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackHoverAfterAccept = Get-CumulativeTraceMatchCount `
                            -TraceText $attackTraceAfterInput `
                            -Pattern 'hover-wait phase=begin'
                        if ($attackHoverAfterAccept -gt $attackHoverBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackHoverDeadline)
                    if ($attackHoverAfterAccept -le $attackHoverBefore) {
                        throw 'attack sequence did not publish its native hover wait'
                    }
                    $battleActionFramePattern =
                        '(?m)^battle-action-frame actor=' +
                        [string] $attackUnit +
                        ' selected=' + [string] $attackTarget +
                        ' frame=(?<frame>\d+) ' +
                        'actor-cell=(?<actor_x>-?\d+),(?<actor_y>-?\d+) ' +
                        'selected-cell=(?<selected_x>-?\d+),(?<selected_y>-?\d+)\r?$'
                    $attackCardFramePattern =
                        '(?m)^action-card-frame unit=' +
                        [string] $attackTarget +
                        ' mode=(?<mode>\d+) frame=(?<frame>\d+) ' +
                        'attack=(?<attack>\d+) movement=(?<movement>\d+)\r?$'
                    Invoke-StoryMouseClick `
                        -X $attackEnemyPosition.X `
                        -Y $attackEnemyPosition.Y `
                        -Synchronous `
                        -SyntheticCursor

                    # Normal attacks settle through the native action-panel
                    # HP cap. The action-sound family 0x3f path is the special
                    # attack presentation and is not a universal normal-attack
                    # damage oracle.
                    $attackDamageDeadline = (Get-Date).AddSeconds(60)
                    do {
                        if (-not (Get-Process -Id $gameProcessId `
                                -ErrorAction SilentlyContinue)) {
                            throw 'game exited while resolving an attack'
                        }
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfter = Get-RuntimeTraceText
                        $attackDamageAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            'action-panel-attack-damage attacker=')).Count
                        if ($attackDamageAfter -gt $attackDamageBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackDamageDeadline)
                    if ($attackDamageAfter -le $attackDamageBefore) {
                        throw 'enemy target did not reach native HP settlement'
                    }
                    $damageMatches = [regex]::Matches(
                        $attackTraceAfter,
                        '(?m)^action-panel-attack-damage ' +
                        'attacker=(?<attacker>\d+) ' +
                        'defender=(?<target>\d+) before=(?<before>\d+) ' +
                        'requested=(?<requested>\d+) after=(?<after>\d+)\r?$')
                    $damageMatches = @($damageMatches | Where-Object {
                        [int] $_.Groups['target'].Value -eq $attackTarget -and
                            [uint32] $_.Groups['after'].Value -lt
                                [uint32] $_.Groups['before'].Value
                    })
                    if ($damageMatches.Count -eq 0) {
                        throw 'attack trace did not contain structured damage evidence'
                    }
                    $damageMatch = $damageMatches[$damageMatches.Count - 1]
                    $damageBeforeValue = [uint32] $damageMatch.Groups['before'].Value
                    $damageAfterValue = [uint32] $damageMatch.Groups['after'].Value
                    $damageAttacker = [int] $damageMatch.Groups['attacker'].Value
                    $damageTarget = [int] $damageMatch.Groups['target'].Value
                    if ($damageAttacker -ne $attackUnit) {
                        throw ('attack resolver used unit {0}, expected {1}' -f
                            $damageAttacker, $attackUnit)
                    }
                    if ($damageTarget -ne $attackTarget) {
                        throw ('attack resolver targeted unit {0}, expected {1}' -f
                            $damageTarget, $attackTarget)
                    }
                    if ($damageAfterValue -ge $damageBeforeValue) {
                        throw ('attack did not reduce target value: {0}->{1}' -f
                            $damageBeforeValue, $damageAfterValue)
                    }

                    $allBattleActionFrames = [regex]::Matches(
                        $attackTraceAfter, $battleActionFramePattern)
                    $attackAnimation = $null
                    for ($frameStart = 0;
                            $frameStart -le $allBattleActionFrames.Count - 27;
                            ++$frameStart) {
                        $candidateFrames = @(
                            $allBattleActionFrames[
                                $frameStart..($frameStart + 26)])
                        $sequential = $true
                        for ($frameOffset = 0; $frameOffset -lt 27;
                                ++$frameOffset) {
                            if ([int] $candidateFrames[$frameOffset].
                                    Groups['frame'].Value -ne $frameOffset) {
                                $sequential = $false
                                break
                            }
                        }
                        if (-not $sequential) { continue }
                        $selectedCells = @(
                            $candidateFrames | ForEach-Object {
                                '{0},{1}' -f
                                    $_.Groups['selected_x'].Value,
                                    $_.Groups['selected_y'].Value
                            } | Sort-Object -Unique)
                        $actorCells = @(
                            $candidateFrames | ForEach-Object {
                                '{0},{1}' -f
                                    $_.Groups['actor_x'].Value,
                                    $_.Groups['actor_y'].Value
                            } | Sort-Object -Unique)
                        if ($selectedCells.Count -ne 1 -or
                                $actorCells.Count -ne 1) {
                            continue
                        }
                        $attackAnimation = [pscustomobject] @{
                            Frames = $candidateFrames
                            SelectedCell = $selectedCells[0]
                            ActorCell = $actorCells[0]
                        }
                    }
                    if ($null -eq $attackAnimation) {
                        throw ('attack did not execute 27 stable battle-animation ' +
                            'frames for unit {0} against unit {1}' -f
                            $attackUnit, $attackTarget)
                    }
                    $attackBranchPattern =
                        '(?m)^battle-action-branch actor=' +
                        [string] $attackUnit +
                        ' classed=(?<classed>[01]) special=(?<special>[01])\r?$'
                    $attackBranchMatches = @(
                        [regex]::Matches($attackTraceAfter, $attackBranchPattern))
                    if ($attackBranchMatches.Count -le $attackBranchBefore) {
                        throw 'attack did not publish its frame-8 action branch'
                    }
                    $attackBranch = $attackBranchMatches[
                        $attackBranchMatches.Count - 1]
                    $attackClassed = [int] $attackBranch.Groups['classed'].Value
                    $attackSpecial = [int] $attackBranch.Groups['special'].Value
                    if ($attackSpecial -ne 0) {
                        $attackTintAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            ('(?m)^battle-action-tint actor=' +
                                [string] $attackUnit +
                                ' frames=6\r?$'))).Count
                        if ($attackTintAfter -le $attackTintBefore) {
                            throw ('special attack branch did not execute ' +
                                'the six tinted action frames')
                        }
                    }
                    if ($attackClassed -ne 0) {
                        $attackClassedHoldAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            ('(?m)^battle-action-classed-hold actor=' +
                                [string] $attackUnit +
                                ' ticks=8\r?$'))).Count
                        if ($attackClassedHoldAfter -le $attackClassedHoldBefore) {
                            throw ('class-dependent attack branch did not ' +
                                'execute its eight-tick hold')
                        }
                    }

                    $allAttackCardFrames = [regex]::Matches(
                        $attackTraceAfter, $attackCardFramePattern)
                    $attackCardAnimation = $null
                    for ($cardStart = 0;
                            $cardStart -le $allAttackCardFrames.Count - 5;
                            ++$cardStart) {
                        $candidateCards = @(
                            $allAttackCardFrames[
                                $cardStart..($cardStart + 4)])
                        $cardSequence = [pscustomobject] @{
                            Frames = $candidateCards
                            FinalAttack = [uint32] $candidateCards[4].
                                Groups['attack'].Value
                        }
                        $expectedFrame = 4
                        $previousAttack = [uint32]::MaxValue
                        $validCard = $true
                        foreach ($cardFrame in $candidateCards) {
                            $frameValue = [int] $cardFrame.Groups['frame'].Value
                            $attackValue = [uint32] $cardFrame.Groups['attack'].Value
                            if ($frameValue -ne $expectedFrame -or
                                    $attackValue -gt $previousAttack) {
                                $validCard = $false
                                break
                            }
                            $previousAttack = $attackValue
                            $expectedFrame = $expectedFrame - 1
                        }
                        if ($validCard -and
                                $cardSequence.FinalAttack -eq $damageAfterValue) {
                            $attackCardAnimation = $cardSequence
                        }
                    }
                    if ($null -eq $attackCardAnimation) {
                        throw ('attack did not execute a five-frame HP settlement ' +
                            'ending at {0}' -f $damageAfterValue)
                    }

                    $attackMenuDeadline = (Get-Date).AddSeconds(60)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackFinalWindows = Get-GameWindows
                        if ($attackFinalWindows -notmatch
                                'id=1287 class=Button .* visible=True') {
                            break
                        }
                    } while ((Get-Date) -lt $attackMenuDeadline)
                    if ($attackFinalWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'unit action menu remained open after the attack'
                    }
                    $attackFinalTrace = Get-RuntimeTraceText
                    $attackRenderAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $attackFinalTrace -Pattern 'render-map-unit '
                    $attackHoverAfter = Get-CumulativeTraceMatchCount `
                        -TraceText $attackFinalTrace `
                        -Pattern 'hover-wait phase=begin'
                    if ($attackRenderAfter -le $attackRenderBefore -and
                            $attackHoverAfter -le $attackHoverBefore) {
                        throw 'battle input loop did not resume after the attack'
                    }
                    Write-Output (('attack checkpoint: unit={0} {1},{2}->{3},{4} attacked unit={5} at {6},{7}; HP {8}->{9}; action-frames={10} defender-cell={11} settlement-frames={12} branch={13} special={14}') -f
                        $attackUnit, $attackStart.X, $attackStart.Y,
                        $attackDestination.X, $attackDestination.Y,
                        $attackTarget, $attackEnemyPosition.X,
                        $attackEnemyPosition.Y, $damageBeforeValue,
                        $damageAfterValue, $attackAnimation.Frames.Count,
                        $attackAnimation.SelectedCell,
                        $attackCardAnimation.Frames.Count,
                        $(if ($attackClassed -ne 0) { 'classed' } else { 'ordinary' }),
                        $attackSpecial)
                } elseif ($ExerciseMovement) {
                    # A friendly unit starts selected only after the battle loop
                    # is active again. Click the sprite, then a visible adjacent
                    # map cell. The original target-selection loop must move the
                    # unit and only then open the action menu at its destination.
                    $movementTraceBefore = Get-RuntimeTraceText
                    $movementPositions = @{}
                    $movementRenderMatches = [regex]::Matches(
                        $movementTraceBefore,
                        '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                        'unit=(?<unit>\d+)\r?$')
                    foreach ($movementMatch in $movementRenderMatches) {
                        $movementPositions[
                            [int] $movementMatch.Groups['unit'].Value] =
                            [pscustomobject] @{
                                X = [int] $movementMatch.Groups['x'].Value
                                Y = [int] $movementMatch.Groups['y'].Value
                            }
                    }
                    $movementUnit = -1
                    $movementStart = $null
                    $movementDestinations = @()
                    $movementTargetBefore = 0
                    $movementActionPattern = ''
                    $movementActionEndPattern = ''
                    $movementActionBeginsBefore = 0
                    $movementActionBeginsAfter = 0
                    $movementTraceAfterClick = $movementTraceBefore

                    foreach ($friendlyUnit in @(0, 15, 16, 17, 21, 22)) {
                        if (-not $movementPositions.ContainsKey($friendlyUnit)) {
                            continue
                        }
                        $candidateStart = $movementPositions[$friendlyUnit]
                        $candidateActionPattern =
                            '(?m)^battle-unit-action begin unit=' +
                            [string] $friendlyUnit + '\r?$'
                        $candidateActionEndPattern =
                            '(?m)^battle-unit-action end unit=' +
                            [string] $friendlyUnit + ' result=\d+\r?$'
                        $candidateTargetPattern =
                            '(?m)^action-target-selection record=' +
                            [string] $friendlyUnit +
                            ' identity=\d+ initial=(?<state>\d+) ' +
                            'budget=\d+ propagated=\d+\r?$'
                        $candidateTraceBefore = Get-RuntimeTraceText
                        $candidateBeginsBefore =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $candidateTraceBefore `
                                -Pattern $candidateActionPattern
                        $candidateTargetsBefore =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $candidateTraceBefore `
                                -Pattern $candidateTargetPattern

                        Invoke-StoryMouseClick `
                            -X $candidateStart.X `
                            -Y $candidateStart.Y `
                            -WaitForMapCursor
                        $candidateDeadline = (Get-Date).AddSeconds(5)
                        $candidateBeginCount = $candidateBeginsBefore
                        do {
                            Start-Sleep -Milliseconds 100
                            $candidateTrace = Get-RuntimeTraceText
                            $candidateBeginCount =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText $candidateTrace `
                                    -Pattern $candidateActionPattern
                            if ($candidateBeginCount -gt
                                    $candidateBeginsBefore) {
                                break
                            }
                        } while ((Get-Date) -lt $candidateDeadline)
                        if ($candidateBeginCount -le $candidateBeginsBefore) {
                            Invoke-StoryMouseClick `
                                -X $candidateStart.X `
                                -Y $candidateStart.Y `
                                -Synchronous `
                                -SyntheticCursor
                            $candidateDeadline = (Get-Date).AddSeconds(3)
                            do {
                                Start-Sleep -Milliseconds 100
                                $candidateTrace = Get-RuntimeTraceText
                                $candidateBeginCount =
                                    Get-CumulativeTraceMatchCount `
                                        -TraceText $candidateTrace `
                                        -Pattern $candidateActionPattern
                                if ($candidateBeginCount -gt
                                        $candidateBeginsBefore) {
                                    break
                                }
                            } while ((Get-Date) -lt $candidateDeadline)
                            if ($candidateBeginCount -le
                                    $candidateBeginsBefore) {
                                continue
                            }
                        }

                        # Only native state 0xFF enters the target polling
                        # loop. States 0, 1, 5 and 6 are immediate rejection
                        # modes and may still show a modal message before the
                        # action entry returns.
                        $candidateTargetDeadline = (Get-Date).AddSeconds(5)
                        $candidateTargetMatches = [regex]::Matches(
                            $candidateTrace, $candidateTargetPattern)
                        do {
                            if ($candidateTargetMatches.Count -gt
                                    $candidateTargetsBefore) {
                                break
                            }
                            Start-Sleep -Milliseconds 100
                            $candidateTrace = Get-RuntimeTraceText
                            $candidateTargetMatches = [regex]::Matches(
                                $candidateTrace, $candidateTargetPattern)
                        } while ((Get-Date) -lt $candidateTargetDeadline)
                        if ($candidateTargetMatches.Count -le
                                $candidateTargetsBefore) {
                            continue
                        }
                        $candidateTargetMatch =
                            $candidateTargetMatches[
                                $candidateTargetMatches.Count - 1]
                        if ([int] $candidateTargetMatch.Groups['state'].Value -ne
                                0xFF) {
                            continue
                        }

                        $movementUnit = $friendlyUnit
                        $movementStart = $candidateStart
                        $movementTraceAfterClick = $candidateTrace
                        $movementActionPattern = $candidateActionPattern
                        $movementActionEndPattern = $candidateActionEndPattern
                        $movementActionBeginsBefore = $candidateBeginsBefore
                        $movementActionBeginsAfter = $candidateBeginCount
                        $movementFramePattern =
                            '(?m)^advance-unit-frame unit=' +
                            [string] $friendlyUnit +
                            ' direction=(?<direction>\d+) ' +
                            'frame=(?<frame>\d+) ' +
                            'x=(?<x>\d+) y=(?<y>\d+)\r?$'
                        $movementFramesBefore =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $movementTraceAfterClick `
                                -Pattern $movementFramePattern
                        $movementTargetBefore =
                            Get-CumulativeTraceMatchCount `
                                -TraceText $movementTraceAfterClick `
                                -Pattern 'selected-unit-action target-select result=1'
                        $movementDestinations = @(
                            [pscustomobject] @{
                                X = $candidateStart.X
                                Y = $candidateStart.Y - 0x30
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X + 0x30
                                Y = $candidateStart.Y
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X
                                Y = $candidateStart.Y + 0x30
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X - 0x30
                                Y = $candidateStart.Y
                            })
                        break
                    }
                    if ($movementUnit -eq -1) {
                        throw 'no active friendly unit accepted movement selection'
                    }
                    if ($env:CAOCAO_GATE_PAUSE_BEFORE_MOVEMENT_CLICK) {
                        $movementPauseSeconds = [int](
                            $env:CAOCAO_GATE_PAUSE_BEFORE_MOVEMENT_CLICK)
                        Write-Output (('movement pre-click pause: unit={0} ' +
                            'start={1},{2} pid={3} desktop={4} seconds={5}') -f
                            $movementUnit, $movementStart.X,
                            $movementStart.Y, $gameProcessId,
                            $desktopName, $movementPauseSeconds)
                        Write-Output (Get-GameWindows)
                        Start-Sleep -Seconds $movementPauseSeconds
                    }

                    $movementDestination = $null
                    $movementSelectionActive = $true
                    foreach ($candidateDestination in $movementDestinations) {
                        if ($candidateDestination.X -lt 0 -or
                                $candidateDestination.Y -lt 0) {
                            continue
                        }
                        if (-not $movementSelectionActive) {
                            $movementTraceBeforeReselect =
                                Get-RuntimeTraceText
                            $movementBeginsBeforeReselect =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText $movementTraceBeforeReselect `
                                    -Pattern $movementActionPattern
                            Invoke-StoryMouseClick `
                                -X $movementStart.X `
                                -Y $movementStart.Y `
                                -WaitForMapCursor
                            $movementReselectDeadline =
                                (Get-Date).AddSeconds(8)
                            do {
                                Start-Sleep -Milliseconds 100
                                $movementTraceAfterReselect =
                                    Get-RuntimeTraceText
                                $movementBeginsAfterReselect =
                                    ([regex]::Matches(
                                        $movementTraceAfterReselect,
                                        $movementActionPattern)).Count
                                if ($movementBeginsAfterReselect -gt
                                        $movementBeginsBeforeReselect) {
                                    $movementSelectionActive = $true
                                    break
                                }
                            } while ((Get-Date) -lt
                                $movementReselectDeadline)
                            if (-not $movementSelectionActive) {
                                throw ('friendly unit could not be reselected ' +
                                    'for another movement target: unit={0}' -f
                                    $movementUnit)
                            }
                        }
                        $movementEndsBeforeClick =
                            Get-CumulativeTraceMatchCount `
                                -TraceText (Get-RuntimeTraceText) `
                                -Pattern $movementActionEndPattern
                        Invoke-StoryMouseClick `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y `
                            -WaitForMapCursor
                        $movementDeadline = (Get-Date).AddSeconds(8)
                        do {
                            if (-not (Get-Process -Id $gameProcessId `
                                    -ErrorAction SilentlyContinue)) {
                                throw 'game exited while moving a friendly unit'
                            }
                            Start-Sleep -Milliseconds 100
                            $movementWindows = Get-GameWindows
                            if ($movementWindows -match
                                    'id=1291 class=Button .* visible=True') {
                                $movementDestination = $candidateDestination
                                break
                            }
                            $movementEndsAfterClick =
                                Get-CumulativeTraceMatchCount `
                                    -TraceText (Get-RuntimeTraceText) `
                                    -Pattern $movementActionEndPattern
                            if ($movementEndsAfterClick -gt
                                    $movementEndsBeforeClick) {
                                $movementSelectionActive = $false
                                break
                            }
                        } while ((Get-Date) -lt $movementDeadline)
                        if ($null -ne $movementDestination) { break }
                    }
                    if ($null -eq $movementDestination) {
                        throw 'friendly unit did not move and open its action menu'
                    }

                    $movementTraceAfter = Get-RuntimeTraceText
                    $movementTargetAfter =
                        Get-CumulativeTraceMatchCount `
                            -TraceText $movementTraceAfter `
                            -Pattern 'selected-unit-action target-select result=1'
                    if ($movementTargetAfter -le $movementTargetBefore) {
                        throw 'friendly movement did not complete native target selection'
                    }
                    $destinationRendered = [regex]::IsMatch(
                        $movementTraceAfter,
                        ('(?m)^render-map-unit x={0} y={1} unit={2}\r?$' -f
                            $movementDestination.X,
                            $movementDestination.Y,
                            $movementUnit))
                    if (-not $destinationRendered) {
                        throw ('friendly unit {0} was not rendered at movement destination {1},{2}' -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y)
                    }
                    $allMovementFrames = [regex]::Matches(
                        $movementTraceAfter, $movementFramePattern)
                    if ($allMovementFrames.Count -le $movementFramesBefore) {
                        throw 'movement completed without rendering any native transition frames'
                    }
                    $newMovementFrames = @(
                        $allMovementFrames |
                            Select-Object -Skip $movementFramesBefore)
                    $intermediateMovementFrames = @(
                        $newMovementFrames | Where-Object {
                            [int] $_.Groups['frame'].Value -gt 0 -and
                                [int] $_.Groups['frame'].Value -lt 0x30
                        })
                    if ($newMovementFrames.Count -lt 2 -or
                            $intermediateMovementFrames.Count -eq 0) {
                        throw ('movement completed without intermediate animation: ' +
                            'rendered {0} frame(s)' -f $newMovementFrames.Count)
                    }
                    $movementFramePositions = @(
                        $newMovementFrames | ForEach-Object {
                            '{0},{1}' -f $_.Groups['x'].Value,
                                $_.Groups['y'].Value
                        } | Sort-Object -Unique)
                    if ($movementFramePositions.Count -lt 2) {
                        throw 'movement transition rendered only one screen position'
                    }
                    $lastMovementFrame = [int] (
                        $newMovementFrames[$newMovementFrames.Count - 1].
                            Groups['frame'].Value)
                    if ($lastMovementFrame -ne 0x30) {
                        throw ('movement transition ended at frame {0}, expected 48' -f
                            $lastMovementFrame)
                    }
                    Write-Output (('movement checkpoint: unit={0} {1},{2}->{3},{4} action menu opened after arrival; frames={5} intermediate={6} positions={7}') -f
                        $movementUnit, $movementStart.X, $movementStart.Y,
                        $movementDestination.X, $movementDestination.Y,
                        $newMovementFrames.Count,
                        $intermediateMovementFrames.Count,
                        $movementFramePositions.Count)

                    if ($env:CAOCAO_GATE_PAUSE_AFTER_MOVEMENT_MENU) {
                        $movementPauseSeconds = [int](
                            $env:CAOCAO_GATE_PAUSE_AFTER_MOVEMENT_MENU)
                        Write-Output (('movement post-arrival pause: unit={0} ' +
                            'destination={1},{2} pid={3} desktop={4} seconds={5}') -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y, $gameProcessId,
                            $desktopName, $movementPauseSeconds)
                        Write-Output (Get-GameWindows)
                        Start-Sleep -Seconds $movementPauseSeconds
                    }

                    if ($ExerciseMovementCancel) {
                        $cancelTraceBefore = Get-RuntimeTraceText
                        $cancelInputBefore = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTraceBefore `
                            -Pattern 'selected-unit-action input=255'
                        $cancelRenderBefore = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTraceBefore `
                            -Pattern 'render-map-unit '
                        $cancelHoverBefore = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTraceBefore `
                            -Pattern 'hover-wait phase=begin'

                        # Resource 0x117 contains the native IDCANCEL button
                        # (control 2). Its command path must end the modal with
                        # 0xFF, which drives selected-unit-action's restoration
                        # branch.
                        $movementCancelPosition =
                            ((10 -band 0xffff) -shl 16) -bor
                                (40 -band 0xffff)
                        $cancelLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1287 `
                            -LParam $movementCancelPosition `
                            -LeftClick `
                            -Post `
                            -Activate)
                        if (-not ($cancelLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('movement cancel action failed: ' +
                                ($cancelLines -join '; '))
                        }
                        $cancelDeadline = (Get-Date).AddSeconds(15)
                        $cancelInputObserved = $false
                        do {
                            Start-Sleep -Milliseconds 100
                            $cancelTrace = Get-RuntimeTraceText
                            $cancelInputAfter = Get-CumulativeTraceMatchCount `
                                -TraceText $cancelTrace `
                                -Pattern 'selected-unit-action input=255'
                            $cancelWindows = Get-GameWindows
                            if ($cancelInputAfter -gt $cancelInputBefore -and
                                    $cancelWindows -notmatch
                                        'id=1287 class=Button .* visible=True') {
                                $cancelInputObserved = $true
                                break
                            }
                        } while ((Get-Date) -lt $cancelDeadline)
                        if (-not $cancelInputObserved) {
                            Write-Output $cancelWindows
                            throw ('movement cancellation did not reach the ' +
                                'native 0xFF input branch')
                        }

                        $cancelTraceAfter = Get-RuntimeTraceText
                        $restoredPositions = Get-LatestRenderedUnitPositions
                        if (-not $restoredPositions.ContainsKey($movementUnit)) {
                            throw ('cancelled unit {0} disappeared from the map' -f
                                $movementUnit)
                        }
                        $restoredPosition = $restoredPositions[$movementUnit]
                        if ($restoredPosition.X -ne $movementStart.X -or
                                $restoredPosition.Y -ne $movementStart.Y) {
                            throw ('cancelled unit {0} did not return to {1},{2}; ' +
                                'latest render was {3},{4}' -f
                                $movementUnit, $movementStart.X,
                                $movementStart.Y, $restoredPosition.X,
                                $restoredPosition.Y)
                        }
                        $cancelRenderAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTraceAfter `
                            -Pattern 'render-map-unit '
                        $cancelHoverAfter = Get-CumulativeTraceMatchCount `
                            -TraceText $cancelTraceAfter `
                            -Pattern 'hover-wait phase=begin'
                        if ($cancelRenderAfter -le $cancelRenderBefore -and
                                $cancelHoverAfter -le $cancelHoverBefore) {
                            throw 'battle input loop did not resume after movement cancellation'
                        }
                        Write-Output (('movement cancel checkpoint: unit={0} ' +
                            'destination={1},{2} restored={3},{4}') -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y, $movementStart.X,
                            $movementStart.Y)
                    } else {
                    $movementActionPosition = ((10 -band 0xffff) -shl 16) -bor
                        (40 -band 0xffff)
                    $movementWaitLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 1291 `
                        -WindowMatchControlId 1287 `
                        -LParam $movementActionPosition `
                        -LeftClick `
                        -Post `
                        -Activate)
                    if (-not ($movementWaitLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('movement wait action failed: ' +
                            ($movementWaitLines -join '; '))
                    }
                    $movementMenuDeadline = (Get-Date).AddSeconds(15)
                    do {
                        Start-Sleep -Milliseconds 100
                        $movementWindows = Get-GameWindows
                        if ($movementWindows -notmatch
                                'id=1287 class=Button .* visible=True') {
                            break
                        }
                    } while ((Get-Date) -lt $movementMenuDeadline)
                    if ($movementWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'movement destination action menu did not close'
                    }
                    Write-Output 'movement checkpoint: destination wait accepted'
                    }
                }
            } else {
                $renderedPositions = @{}
                $renderMatches = [regex]::Matches(
                    $candidateTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                foreach ($match in $renderMatches) {
                    $renderedPositions[[int] $match.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $match.Groups['x'].Value
                            Y = [int] $match.Groups['y'].Value
                        }
                }

                $secondActionUnit = -1
                $secondActionMenuOpened = $false
                $candidateUnits = @($candidateMatches |
                    ForEach-Object { [int] $_.Groups['unit'].Value } |
                    Sort-Object -Unique)
                foreach ($candidateUnit in $candidateUnits) {
                    if (-not $renderedPositions.ContainsKey($candidateUnit)) {
                        continue
                    }
                    $candidatePosition = $renderedPositions[$candidateUnit]
                    Invoke-StoryMouseClick `
                        -X $candidatePosition.X -Y $candidatePosition.Y
                    $secondActionDeadline = (Get-Date).AddSeconds(5)
                    do {
                        Start-Sleep -Milliseconds 100
                        $secondActionWindows = Get-GameWindows
                        if ($secondActionWindows -match
                                'id=1291 class=Button .* visible=True') {
                            $secondActionUnit = $candidateUnit
                            $secondActionMenuOpened = $true
                            break
                        }
                    } while ((Get-Date) -lt $secondActionDeadline)
                    if ($secondActionMenuOpened) { break }
                }
                if (-not $secondActionMenuOpened) {
                    throw 'second active friendly unit did not open an action menu'
                }
                Write-Output (('second unit action checkpoint: menu reopened for ' +
                    'unit={0} from active candidates={1}') -f
                    $secondActionUnit, ($candidateUnits -join ','))
            }
        }

    if ($env:CAOCAO_GATE_STAGE_PAUSE_SECONDS) {
        Start-Sleep -Seconds ([int] $env:CAOCAO_GATE_STAGE_PAUSE_SECONDS)
        Write-Output '--- STAGE WINDOWS AFTER PAUSE ---'
        Get-GameWindows
    }

    if ($env:CAOCAO_GATE_SEND_ADVANCE) {
        $advanceLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0102 `
            -WParam 0x20)
        if (-not ($advanceLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story advance command failed: $($advanceLines -join '; ')"
        }
        $mouseDownLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0201 `
            -WParam 1 `
            -LParam 0x00DC0140 `
            -Activate)
        if (-not ($mouseDownLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story mouse-down command failed: $($mouseDownLines -join '; ')"
        }
        Start-Sleep -Milliseconds 150
        $mouseUpLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0202 `
            -WParam 0 `
            -LParam 0x00DC0140)
        if (-not ($mouseUpLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story mouse-up command failed: $($mouseUpLines -join '; ')"
        }
        Start-Sleep -Seconds 3
        Write-Output '--- STAGE WINDOWS AFTER STORY ADVANCE ---'
        Get-GameWindows
    }
    }

    if ($CaptureBattleCheckpointOnly -and
            -not $battleCheckpointCaptureOnlyCompleted) {
        throw 'battle checkpoint capture-only gate completed without a checkpoint'
    }
    if ($CaptureVictoryEdgeCheckpointOnly -and
            -not $victoryEdgeCheckpointCaptured) {
        throw ('victory-edge checkpoint capture-only gate completed ' +
            'without a checkpoint')
    }

    $runtimeTraceLog = Get-ChildItem `
        -LiteralPath (Join-Path $root 'build-win32\background-logs') `
        -Filter '*.audio-mute-pid.txt' |
        Where-Object {
            (Get-Content -LiteralPath $_.FullName -Raw -ErrorAction SilentlyContinue).Trim() -eq
                [string] $gameProcessId
        } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($null -eq $runtimeTraceLog) {
        throw 'cannot locate the runtime trace for the launched game'
    }
    $traceToken = $runtimeTraceLog.Name.Substring(
        0, $runtimeTraceLog.Name.IndexOf('.', [StringComparison]::Ordinal))
    $tracePath = Join-Path $runtimeTraceLog.DirectoryName "$traceToken.hidden-stderr.log"
    if (-not (Test-Path -LiteralPath $tracePath)) {
        throw 'runtime trace output is missing'
    }
    $traceText = Get-Content -LiteralPath $tracePath -Raw
    if ($traceText -match 'native-exception code=c0000005') {
        throw 'trace instrumentation encountered an access violation'
    }
    # Read the startup proof independently from the large trace snapshot. The
    # game has already been exercised for several minutes at this point, and a
    # second seek to the beginning avoids treating an active-file read race as
    # discarded native-section protection.
    $protectionProof = Select-String `
        -LiteralPath $tracePath `
        -SimpleMatch 'readable code-only mode: protected' `
        -Quiet
    if (-not $protectionProof) {
        throw 'runtime trace does not prove native executable protection'
    }

    $musicProcesses = @(Get-MusicHelperProcesses)
    if ($musicProcesses.Count -ne 0) {
        throw 'muted runtime started Mp3SERV.DAT'
    }
    $audioResult = (& $audioMuter `
        -ProcessId $gameProcessId `
        -WaitSeconds 2 `
        -AllowNoSession | Out-String)
    if ($LASTEXITCODE -ne 0 -or
            $audioResult -notmatch 'No active audio session|Muted [1-9]') {
        throw "final audio mute verification failed: $audioResult"
    }

    $runtimePath = if ($ExerciseSaveGame) {
        'saved slot 1 in an isolated runtime and reloaded the saved stage'
    } elseif ($CaptureBattleCheckpointOnly) {
        'captured the first scenario battle checkpoint without replaying its story'
    } elseif ($CapturePlaythroughCheckpointOnly) {
        ('captured the scenario playthrough checkpoint at round {0}' -f
            $CapturePlaythroughCheckpointAtRound)
    } elseif ($ExerciseLoadGame -and -not $ExerciseLoadedBattle) {
        ('loaded save slot {0} and entered the saved game state' -f
            ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $LoadedCheckpointOnly) {
        ('loaded save slot {0} and preserved its native checkpoint state' -f
            ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $LoadedBattleReadyOnly) {
        (('loaded save slot {0} and reached a player-controlled battle ' +
            'checkpoint') -f ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and
            $LoadedBattleEnemyRoundOverlapOnly) {
        (('loaded save slot {0}, ended the friendly round and verified ' +
            'every final native unit cell is unique') -f
            ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $LoadedBattleMovementCancelOnly) {
        (('loaded save slot {0}, moved a native unit, cancelled its action, ' +
            'and verified immediate coordinate restoration') -f
            ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $CaptureLoadedAttackCheckpoint) {
        (('loaded save slot {0} and captured an attack-ready native ' +
            'checkpoint') -f ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $LoadedBattleAttackOnly) {
        (('loaded save slot {0}, completed one native attack and restored ' +
            'battle input') -f ($LoadSlotIndex + 1))
    } elseif ($ExerciseLoadedBattle -and $LoadedBattleUnitActionOnly) {
        (('loaded save slot {0}, opened a native unit action menu and ' +
            'completed its wait action') -f ($LoadSlotIndex + 1))
    } elseif ($ExercisePlaythrough -or $ExerciseLoadedBattle) {
        'completed the first scenario through native victory with all objective units defeated'
    } elseif ($ExerciseAttack) {
        'completed the first-stage story, enemy round, friendly movement and native attack'
    } elseif ($ExerciseMovementCancel) {
        'completed the first-stage story, enemy round, friendly movement and native cancellation restoration'
    } elseif ($ExerciseMovement) {
        'completed the first-stage story, unit wait, enemy round and friendly movement'
    } elseif ($ExerciseUnitAction) {
        'completed the first-stage story boundary and native wait action'
    } elseif ($ExerciseStory) {
        'completed the first-stage story boundary'
    } elseif ($ExerciseEnvironmentDialog) {
        'applied, reopened and restored the environment settings'
    } elseif ($ExerciseApplicationMenuExtensions) {
        'exercised all five global speed commands, edited a unit-class ' +
            'attack range and restored 1x'
    } else {
        'reached the first stage'
    }
    if (-not [string]::IsNullOrWhiteSpace($EvidenceOutput)) {
        $evidencePath = [System.IO.Path]::GetFullPath($EvidenceOutput)
        $evidenceDirectory = Split-Path -Parent $evidencePath
        if (-not [string]::IsNullOrEmpty($evidenceDirectory)) {
            [void] (New-Item -ItemType Directory -Path $evidenceDirectory `
                -Force)
        }
        $gitRevision = (& git -C $root rev-parse HEAD | Out-String).Trim()
        $traceStream = [System.IO.File]::Open(
            $tracePath,
            [System.IO.FileMode]::Open,
            [System.IO.FileAccess]::Read,
            [System.IO.FileShare]::ReadWrite)
        try {
            $traceHasher = [System.Security.Cryptography.SHA256]::Create()
            try {
                $traceHashBytes = $traceHasher.ComputeHash($traceStream)
                $traceHash = -join ($traceHashBytes | ForEach-Object {
                    $_.ToString('x2')
                })
            } finally {
                $traceHasher.Dispose()
            }
        } finally {
            $traceStream.Dispose()
        }
        $traceFile = $tracePath
        $rootPrefix = $root.TrimEnd('\') + '\'
        if ($tracePath.StartsWith(
                $rootPrefix,
                [StringComparison]::OrdinalIgnoreCase)) {
            $traceFile = $tracePath.Substring($rootPrefix.Length).Replace('\', '/')
        }
        $saveEvidence = $null
        if ($ExerciseSaveGame) {
            $saveEvidence = [ordered] @{
                selectedSlot = $saveSlotIndex + 1
                isolatedDirectory = $sandboxRoot
                sourceArtifactsUnchanged = $true
            }
            $saveEvidence.artifacts = @($saveArtifactNames | ForEach-Object {
                [ordered] @{
                    name = $_
                    previousSha256 = $saveArtifactsBefore[$_].Sha256.ToLowerInvariant()
                    savedSha256 = $saveArtifactsAfter[$_].Sha256.ToLowerInvariant()
                    sourceSha256 = $sourceSaveArtifactsBefore[$_].ToLowerInvariant()
                }
            })
        }
        $hostLibraryPath = Join-Path `
            (Split-Path -Parent $executablePath) 'caocao_readable_host.dll'
        if (-not (Test-Path -LiteralPath $hostLibraryPath)) {
            throw 'readable host library is missing beside the executable'
        }
        $hostLibrarySha256 = (Get-FileHash -LiteralPath $hostLibraryPath `
            -Algorithm SHA256).Hash.ToLowerInvariant()
        $audioRequestEvidence = Get-AudioRequestEvidence `
            -TraceText (Get-RuntimeTraceText)
        $evidence = [ordered] @{
            schemaVersion = 1
            suite = 'code-only-runtime'
            result = 'pass'
            runtimeOutcome = $runtimePath
            recordedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
            elapsedSeconds = [Math]::Round(
                ((Get-Date) - $acceptanceStartedAt).TotalSeconds, 3)
            phaseSeconds = $script:acceptancePhaseSeconds
            sourceRevision = $gitRevision
            executableSha256 = (Get-FileHash -LiteralPath $executablePath `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            hostLibrarySha256 = $hostLibrarySha256
            imageSha256 = (Get-FileHash -LiteralPath $imagePath `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            nativeExecutableSha256 = (Get-FileHash `
                -LiteralPath (Join-Path $nativeDirectoryPath 'Ekd5.exe') `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            traceFile = $traceFile
            traceSha256 = $traceHash
            exercise = [ordered] @{
                story = [bool] $ExerciseStory
                storyChoice = [bool] $ExerciseStoryChoice
                # A full loaded-battle run is a complete scenario
                # playthrough for audit purposes once it reaches an accepted
                # terminal state with every objective satisfied. Focused
                # loaded-battle gates do not emit a top-level playthrough
                # record and therefore cannot satisfy the audit predicate.
                playthrough = [bool] ($ExercisePlaythrough -or
                    $ExerciseLoadedBattle)
                playthroughStallTimeoutSeconds =
                    $PlaythroughStallTimeoutSeconds
                loadedBattle = [bool] $ExerciseLoadedBattle
                loadedBattleReadyOnly = [bool] $LoadedBattleReadyOnly
                loadedCheckpointOnly = [bool] $LoadedCheckpointOnly
                loadedBattleUnitActionOnly = [bool] $LoadedBattleUnitActionOnly
                loadedBattleMovementCancelOnly = [bool] $LoadedBattleMovementCancelOnly
                loadedBattleAttackOnly = [bool] $LoadedBattleAttackOnly
                loadedBattleVictoryBoundaryOnly =
                    [bool] $LoadedBattleVictoryBoundaryOnly
                captureLoadedAttackCheckpoint =
                    [bool] $CaptureLoadedAttackCheckpoint
                loadedBattleEnemyRoundOverlapOnly = [bool] $LoadedBattleEnemyRoundOverlapOnly
                loadedBattleEnemyRoundSweep = [bool] $LoadedBattleEnemyRoundSweep
                captureEnemyMovementCheckpoint = [bool] $CaptureEnemyMovementCheckpoint
                captureEnemyMovementCheckpointOnly =
                    [bool] $CaptureEnemyMovementCheckpointOnly
                capturePlaythroughCheckpointAtRound =
                    $CapturePlaythroughCheckpointAtRound
                capturePlaythroughCheckpointOnly =
                    [bool] $CapturePlaythroughCheckpointOnly
                captureVictoryEdgeCheckpointOnly =
                    [bool] $CaptureVictoryEdgeCheckpointOnly
                captureVictoryEdgeCheckpointHPThreshold =
                    $CaptureVictoryEdgeCheckpointHPThreshold
                captureBattleCheckpointOnly =
                    [bool] $CaptureBattleCheckpointOnly
                unitAction = [bool] $ExerciseUnitAction
                attack = [bool] $ExerciseAttack
                movement = [bool] $ExerciseMovement
                movementCancel = [bool] $ExerciseMovementCancel
                environmentDialog = $environmentDialogExercised
                environmentStateApplied = $environmentStateApplied
                environmentStateRestored = $environmentStateRestored
                loadProgressDialog = $loadProgressDialogExercised
                loadGame = $loadGameExercised
                loadSlotIndex = $LoadSlotIndex
                saveGame = $saveGameExercised
                informationMenus = $informationMenusExercised
                applicationMenuExtensions = $applicationMenuExtensionsExercised
            }
            saveRoundTrip = $saveEvidence
            informationMenu = $informationMenuEvidence
            applicationMenuExtension = $applicationMenuExtensionEvidence
            playthrough = $playthroughEvidence
            loadedCheckpoint = $loadedCheckpointEvidence
            battleCheckpoint = $battleCheckpointEvidence
            loadedAttackCheckpoint = $loadedAttackCheckpointEvidence
            enemyMovementCheckpoint = $enemyMovementCheckpointEvidence
            victoryEdgeCheckpoint = $victoryEdgeCheckpointEvidence
            audioRequests = $audioRequestEvidence
            storyClickLimit = $StoryClicks
            muteEnforced = $true
            nativeExecutableSectionsReadOnly = $true
            tracingStable = $true
            audioSessionAbsentOrMuted = $true
            musicHelperStarted = $false
        }
        [System.IO.File]::WriteAllText(
            $evidencePath,
            ($evidence | ConvertTo-Json -Depth 6) + [Environment]::NewLine,
            [System.Text.UTF8Encoding]::new($false))
        Write-Output "  evidence: $evidencePath"
    }
    Write-Output ('PASS: readable code-only runtime ' + $runtimePath)
    Write-Output "  process: $gameProcessId"
    Write-Output "  desktop: $desktopName"
    Write-Output '  mute: enforced'
    Write-Output '  native executable sections: read-only'
    Write-Output '  tracing: stable'
    Write-Output '  audio session: absent or muted'
    Write-Output '  music helper: not started'
} catch {
    $caughtError = $_
    if (-not $failureEvidenceWritten -and
            -not [string]::IsNullOrWhiteSpace($EvidenceOutput)) {
        $availableTracePath = if (Test-Path Variable:\tracePath) {
            $tracePath
        } else {
            ''
        }
        $errorRecord = [ordered] @{
            schemaVersion = 1
            suite = 'code-only-runtime'
            result = 'fail'
            failureKind = 'runtime-gate-exception'
            failureMessage = $caughtError.Exception.Message
            errorType = $caughtError.Exception.GetType().FullName
            scriptStackTrace = $caughtError.ScriptStackTrace
            recordedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
            elapsedSeconds = [Math]::Round(
                ((Get-Date) - $acceptanceStartedAt).TotalSeconds, 3)
            phaseSeconds = $script:acceptancePhaseSeconds
            sourceRevision =
                (& git -C $root rev-parse HEAD | Out-String).Trim()
            gameProcessId = $gameProcessId
            desktopName = $desktopName
            traceFile = $availableTracePath
            traceSha256 = Get-ReadableFileSha256 -Path $availableTracePath
            # Preserve any checkpoint produced before a later interaction
            # failed. Replaying a successful 195-second story segment just to
            # rediscover the same battle state is unnecessary and hides where
            # the actual regression begins.
            battleCheckpoint = if (Test-Path Variable:\battleCheckpointEvidence) {
                $battleCheckpointEvidence
            } else {
                $null
            }
            loadedCheckpoint = if (Test-Path Variable:\loadedCheckpointEvidence) {
                $loadedCheckpointEvidence
            } else {
                $null
            }
            loadedAttackCheckpoint = if (
                    Test-Path Variable:\loadedAttackCheckpointEvidence) {
                $loadedAttackCheckpointEvidence
            } else {
                $null
            }
            victoryEdgeCheckpoint = if (
                    Test-Path Variable:\victoryEdgeCheckpointEvidence) {
                $victoryEdgeCheckpointEvidence
            } else {
                $null
            }
        }
        try {
            $errorEvidencePath = Write-AcceptanceEvidence `
                -EvidencePath $EvidenceOutput `
                -EvidenceDocument $errorRecord
            if ($null -ne $errorEvidencePath) {
                Write-Output (('failure evidence: {0}') -f
                    $errorEvidencePath)
            }
        } catch {
            Write-Warning ('could not write failure evidence: ' +
                $_.Exception.Message)
        }
    }
    throw $caughtError
} finally {
    if ($controlHostProcessId -gt 0) {
        Stop-Process -Id $controlHostProcessId -Force `
            -ErrorAction SilentlyContinue
    }
    if ($null -ne $controlHostLauncher -and
            -not $controlHostLauncher.HasExited) {
        Stop-Process -Id $controlHostLauncher.Id -Force `
            -ErrorAction SilentlyContinue
    }
    if (-not [string]::IsNullOrWhiteSpace($controlHostReadyFile)) {
        Remove-Item -LiteralPath $controlHostReadyFile -Force `
            -ErrorAction SilentlyContinue
    }
    if ($null -eq $previousControlPipeEnvironment) {
        Remove-Item Env:CAOCAO_CONTROL_PIPE -ErrorAction SilentlyContinue
    } else {
        $env:CAOCAO_CONTROL_PIPE = $previousControlPipeEnvironment
    }
    if ($null -eq $previousControlHostPidEnvironment) {
        Remove-Item Env:CAOCAO_CONTROL_HOST_PID -ErrorAction SilentlyContinue
    } else {
        $env:CAOCAO_CONTROL_HOST_PID = $previousControlHostPidEnvironment
    }
    if ($gameProcessId -gt 0) {
        Stop-Process -Id $gameProcessId -Force -ErrorAction SilentlyContinue
    }
    if ($audioWatcherProcessId -gt 0) {
        Stop-Process -Id $audioWatcherProcessId -Force -ErrorAction SilentlyContinue
    }
    Get-MusicHelperProcesses |
        ForEach-Object {
            Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue
        }
}
