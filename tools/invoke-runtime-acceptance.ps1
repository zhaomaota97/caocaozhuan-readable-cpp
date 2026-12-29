param(
    [switch] $NoCache
)

$ErrorActionPreference = 'Stop'
[string[]] $RuntimeArguments = @($args | ForEach-Object { [string] $_ })
$RuntimeParameters = @{}
for ($argumentIndex = 0; $argumentIndex -lt $RuntimeArguments.Count;
        ++$argumentIndex) {
    $argument = $RuntimeArguments[$argumentIndex]
    if (-not $argument.StartsWith('-')) {
        throw ('unexpected positional runtime argument: ' + $argument)
    }
    $parameterName = $argument.TrimStart('-')
    if ($argumentIndex + 1 -lt $RuntimeArguments.Count -and
            -not $RuntimeArguments[$argumentIndex + 1].StartsWith('-')) {
        $RuntimeParameters[$parameterName] =
            $RuntimeArguments[$argumentIndex + 1]
        ++$argumentIndex
    } else {
        $RuntimeParameters[$parameterName] = $true
    }
}
$root = Split-Path -Parent $PSScriptRoot
$runner = Join-Path $PSScriptRoot 'test-code-only-runtime.ps1'
$cacheRoot = Join-Path $root 'build-win32\.runtime-acceptance-cache'

function Get-NamedArgumentValue {
    param(
        [Parameter(Mandatory = $true)] [string[]] $Arguments,
        [Parameter(Mandatory = $true)] [string] $Name
    )
    for ($index = 0; $index -lt $Arguments.Count; ++$index) {
        if (-not [string]::Equals(
                $Arguments[$index], $Name,
                [StringComparison]::OrdinalIgnoreCase)) {
            continue
        }
        if ($index + 1 -ge $Arguments.Count) { return $null }
        return $Arguments[$index + 1]
    }
    return $null
}

function Resolve-RepositoryPath {
    param([string] $Path)
    if ([string]::IsNullOrWhiteSpace($Path)) { return $null }
    if ([IO.Path]::IsPathRooted($Path)) {
        return [IO.Path]::GetFullPath($Path)
    }
    return [IO.Path]::GetFullPath((Join-Path $root $Path))
}

function Get-FileSha256 {
    param([string] $Path)
    if ([string]::IsNullOrWhiteSpace($Path) -or
            -not (Test-Path -LiteralPath $Path -PathType Leaf)) {
        return ''
    }
    return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).
        Hash.ToLowerInvariant()
}

function Get-DirectoryFingerprintCachePath {
    param([string] $Directory)
    $rootPath = [IO.Path]::GetFullPath($Directory).TrimEnd(
        [IO.Path]::DirectorySeparatorChar,
        [IO.Path]::AltDirectorySeparatorChar)
    $digest = [Security.Cryptography.SHA256]::Create()
    try {
        $bytes = [Text.Encoding]::UTF8.GetBytes(
            $rootPath.ToUpperInvariant())
        $key = -join ($digest.ComputeHash($bytes) | ForEach-Object {
            $_.ToString('x2')
        })
    } finally {
        $digest.Dispose()
    }
    return (Join-Path $cacheRoot ('directory-' + $key + '.json'))
}

function Get-DirectoryContentSha256 {
    param([string] $Directory)
    if ([string]::IsNullOrWhiteSpace($Directory) -or
            -not (Test-Path -LiteralPath $Directory -PathType Container)) {
        return ''
    }

    $rootPath = [IO.Path]::GetFullPath($Directory).TrimEnd(
        [IO.Path]::DirectorySeparatorChar,
        [IO.Path]::AltDirectorySeparatorChar)
    $rootPrefix = $rootPath + [IO.Path]::DirectorySeparatorChar
    $files = @(Get-ChildItem -LiteralPath $rootPath -File -Recurse |
        Sort-Object FullName)
    $cachePath = Get-DirectoryFingerprintCachePath $rootPath
    $previous = $null
    if (Test-Path -LiteralPath $cachePath -PathType Leaf) {
        try {
            $previous = Get-Content -LiteralPath $cachePath -Raw |
                ConvertFrom-Json
            if ($previous.schemaVersion -ne 1 -or
                    -not [string]::Equals(
                        [string] $previous.root,
                        $rootPath,
                        [StringComparison]::OrdinalIgnoreCase)) {
                $previous = $null
            }
        } catch {
            $previous = $null
        }
    }

    # Reuse content hashes when size and modification time prove a file was
    # not changed. This keeps the same exact content identity while avoiding
    # rereading the ~1.1 GiB shipped resource tree on every cached gate.
    $metadataDigest = [Security.Cryptography.SHA256]::Create()
    try {
        foreach ($file in $files) {
            if (-not $file.FullName.StartsWith(
                    $rootPrefix, [StringComparison]::OrdinalIgnoreCase)) {
                throw ('directory entry escaped its root: ' + $file.FullName)
            }
            $relative = $file.FullName.Substring($rootPrefix.Length).
                Replace('\', '/')
            $header = [Text.Encoding]::UTF8.GetBytes(
                $relative + ([char] 0) + $file.Length + ([char] 0) +
                $file.LastWriteTimeUtc.Ticks + ([char] 0))
            [void] $metadataDigest.TransformBlock(
                $header, 0, $header.Length, $null, 0)
        }
        [void] $metadataDigest.TransformFinalBlock([byte[]]::new(0), 0, 0)
        $metadataKey = -join ($metadataDigest.Hash | ForEach-Object {
            $_.ToString('x2')
        })
    } finally {
        $metadataDigest.Dispose()
    }
    if ($null -ne $previous -and
            [string]::Equals(
                [string] $previous.metadataKey,
                $metadataKey,
                [StringComparison]::Ordinal)) {
        return [string] $previous.contentFingerprint
    }

    $previousFiles = @{}
    if ($null -ne $previous) {
        foreach ($entry in @($previous.files)) {
            if ($null -ne $entry -and
                    -not [string]::IsNullOrWhiteSpace([string] $entry.relative)) {
                $previousFiles[[string] $entry.relative] = $entry
            }
        }
    }
    $currentFiles = [Collections.Generic.List[object]]::new()
    $digest = [Security.Cryptography.SHA256]::Create()
    try {
        foreach ($file in $files) {
            $relative = $file.FullName.Substring($rootPrefix.Length).
                Replace('\', '/')
            $reusable = $previousFiles[$relative]
            $hash = ''
            if ($null -ne $reusable -and
                    [long] $reusable.length -eq [long] $file.Length -and
                    [long] $reusable.lastWriteTimeUtcTicks -eq
                        [long] $file.LastWriteTimeUtc.Ticks -and
                    -not [string]::IsNullOrWhiteSpace(
                        [string] $reusable.sha256)) {
                $hash = [string] $reusable.sha256
            } else {
                $stream = [IO.File]::Open(
                    $file.FullName, [IO.FileMode]::Open,
                    [IO.FileAccess]::Read, [IO.FileShare]::Read)
                $hasher = [Security.Cryptography.SHA256]::Create()
                try {
                    $hash = -join ($hasher.ComputeHash($stream) |
                        ForEach-Object { $_.ToString('x2') })
                } finally {
                    $hasher.Dispose()
                    $stream.Dispose()
                }
            }
            $currentFiles.Add([pscustomobject] @{
                relative = $relative
                length = [long] $file.Length
                lastWriteTimeUtcTicks = [long] $file.LastWriteTimeUtc.Ticks
                sha256 = $hash
            })
            $header = [Text.Encoding]::UTF8.GetBytes(
                $relative + ([char] 0) + $file.Length + ([char] 0) +
                $hash + ([char] 0))
            [void] $digest.TransformBlock(
                $header, 0, $header.Length, $null, 0)
        }
        [void] $digest.TransformFinalBlock([byte[]]::new(0), 0, 0)
        $contentFingerprint = -join ($digest.Hash | ForEach-Object {
            $_.ToString('x2')
        })
    } finally {
        $digest.Dispose()
    }

    try {
        [void] [IO.Directory]::CreateDirectory($cacheRoot)
        $temporary = $cachePath + '.' + [guid]::NewGuid().ToString('N') +
            '.tmp'
        $document = [ordered] @{
            schemaVersion = 1
            root = $rootPath
            metadataKey = $metadataKey
            contentFingerprint = $contentFingerprint
            files = $currentFiles.ToArray()
        }
        [IO.File]::WriteAllText(
            $temporary,
            ($document | ConvertTo-Json -Depth 4) + [Environment]::NewLine,
            [Text.UTF8Encoding]::new($false))
        if (Test-Path -LiteralPath $cachePath -PathType Leaf) {
            [IO.File]::Replace($temporary, $cachePath, $null)
        } else {
            [IO.File]::Move($temporary, $cachePath)
        }
    } catch {
        # Cache persistence is an optimization; it cannot invalidate a
        # successfully computed directory identity.
        if ($null -ne $temporary -and
                (Test-Path -LiteralPath $temporary -PathType Leaf)) {
            Remove-Item -LiteralPath $temporary -Force -ErrorAction SilentlyContinue
        }
    }
    return $contentFingerprint
}

function Test-CheckpointDependencies {
    param($Value)
    if ($null -eq $Value) { return $true }
    if ($Value -is [System.Collections.IEnumerable] -and
            $Value -isnot [string]) {
        foreach ($item in $Value) {
            if (-not (Test-CheckpointDependencies $item)) { return $false }
        }
        return $true
    }
    if ($Value -is [pscustomobject]) {
        $properties = $Value.PSObject.Properties
        $directoryProperty = $properties['nativeDirectory']
        $checkpointDirectory = [string] $(if ($null -eq $directoryProperty) {
            ''
        } else {
            $directoryProperty.Value
        })
        if ($null -ne $directoryProperty -and
                -not [string]::IsNullOrWhiteSpace($checkpointDirectory) -and
                -not (Test-Path -LiteralPath $checkpointDirectory -PathType Container)) {
            return $false
        }
        foreach ($property in $properties) {
            if (-not (Test-CheckpointDependencies $property.Value)) {
                return $false
            }
        }
    }
    return $true
}

function Get-AcceptanceKey {
    param(
        [string] $NativeDirectory,
        [string] $EvidenceOutput
    )
    $digest = [Security.Cryptography.SHA256]::Create()
    try {
        $harnessFiles = @(
            $runner,
            (Join-Path $PSScriptRoot 'run-desktop-background.ps1'),
            (Join-Path $PSScriptRoot 'audit-hidden-windows.ps1'),
            (Join-Path $PSScriptRoot 'invoke-hidden-desktop-control.ps1'),
            (Join-Path $PSScriptRoot 'mute-process-audio.ps1')
        )
        $executableArgument = Get-NamedArgumentValue `
            -Arguments $RuntimeArguments -Name '-Executable'
        $imageArgument = Get-NamedArgumentValue `
            -Arguments $RuntimeArguments -Name '-Image'
        $executable = Resolve-RepositoryPath $(if (
                [string]::IsNullOrWhiteSpace($executableArgument)) {
                '.\build-win32\Release\caocao_readable_remake.exe'
            } else {
                $executableArgument
            })
        $image = Resolve-RepositoryPath $(if (
                [string]::IsNullOrWhiteSpace($imageArgument)) {
                '.\build\native-image\Ekd5.image.bin'
            } else {
                $imageArgument
            })
        $hostLibrary = Join-Path (Split-Path -Parent $executable) `
            'caocao_readable_host.dll'
        $nativeExecutable = Join-Path $NativeDirectory 'Ekd5.exe'
        $identity = @(
            'schema=1',
            'runner=' + (Get-FileSha256 $runner),
            'wrapper=' + (Get-FileSha256 $PSCommandPath),
            'harness=' + (($harnessFiles | ForEach-Object {
                (Get-FileSha256 $_) + ':' + $_
            }) -join '|'),
            'executable=' + (Get-FileSha256 $executable),
            'host-library=' + (Get-FileSha256 $hostLibrary),
            'image=' + (Get-FileSha256 $image),
            'native-executable=' + (Get-FileSha256 $nativeExecutable),
            'native-directory=' + [IO.Path]::GetFullPath($NativeDirectory),
            'evidence-output=' + $EvidenceOutput,
            'arguments=' + ($RuntimeArguments -join ([char] 0))
        ) -join [Environment]::NewLine
        $bytes = [Text.Encoding]::UTF8.GetBytes($identity)
        $hash = $digest.ComputeHash($bytes)
        return (-join ($hash | ForEach-Object { $_.ToString('x2') }))
    } finally {
        $digest.Dispose()
    }
}

function Test-CacheEntry {
    param(
        [Parameter(Mandatory = $true)] $Entry,
        [Parameter(Mandatory = $true)] [string] $NativeFingerprint
    )
    if ($Entry.schemaVersion -ne 1 -or
            $Entry.nativeFingerprint -ne $NativeFingerprint) {
        return $false
    }
    $evidenceOutput = [string] $Entry.evidenceOutput
    if (-not (Test-Path -LiteralPath $evidenceOutput -PathType Leaf)) {
        return $false
    }
    if ((Get-FileSha256 $evidenceOutput) -ne [string] $Entry.evidenceSha256) {
        return $false
    }
    try {
        $evidence = Get-Content -LiteralPath $evidenceOutput -Raw |
            ConvertFrom-Json
    } catch {
        return $false
    }
    if ($evidence.result -ne 'pass') { return $false }
    foreach ($name in @(
            'loadedCheckpoint',
            'battleCheckpoint',
            'loadedAttackCheckpoint',
            'enemyMovementCheckpoint',
            'victoryEdgeCheckpoint',
            'playthrough')) {
        if (-not (Test-CheckpointDependencies $evidence.$name)) {
            return $false
        }
    }
    if (-not [string]::IsNullOrWhiteSpace([string] $evidence.traceFile) -and
            -not (Test-Path -LiteralPath (Resolve-RepositoryPath (
                [string] $evidence.traceFile)) -PathType Leaf)) {
        return $false
    }
    return $true
}

$nativeDirectoryArgument = Get-NamedArgumentValue `
    -Arguments $RuntimeArguments -Name '-NativeDirectory'
$evidenceOutputArgument = Get-NamedArgumentValue `
    -Arguments $RuntimeArguments -Name '-EvidenceOutput'
$nativeDirectory = Resolve-RepositoryPath $nativeDirectoryArgument
$evidenceOutput = Resolve-RepositoryPath $evidenceOutputArgument

if ($NoCache -or [string]::IsNullOrWhiteSpace($nativeDirectory) -or
        [string]::IsNullOrWhiteSpace($evidenceOutput)) {
    & $runner @RuntimeParameters
    exit $LASTEXITCODE
}

$key = Get-AcceptanceKey `
    -NativeDirectory $nativeDirectory -EvidenceOutput $evidenceOutput
$entryPath = Join-Path $cacheRoot ($key + '.json')
[void] [IO.Directory]::CreateDirectory($cacheRoot)
$fingerprint = Get-DirectoryContentSha256 -Directory $nativeDirectory
if (Test-Path -LiteralPath $entryPath -PathType Leaf) {
    try {
        $entry = Get-Content -LiteralPath $entryPath -Raw | ConvertFrom-Json
        if (Test-CacheEntry -Entry $entry -NativeFingerprint $fingerprint) {
            Write-Output ('PASS (unchanged runtime evidence reused): ' +
                $evidenceOutputArgument)
            Write-Output ('  cached elapsed seconds: {0}' -f
                $entry.elapsedSeconds)
            exit 0
        }
    } catch {
        # A malformed or stale cache entry is never evidence; run the gate.
    }
}

$started = Get-Date
& $runner @RuntimeParameters
$exitCode = $LASTEXITCODE
if ($exitCode -ne 0) { exit $exitCode }

$evidence = Get-Content -LiteralPath $evidenceOutput -Raw | ConvertFrom-Json
if ($evidence.result -ne 'pass') {
    throw 'runtime runner exited successfully without passing evidence'
}
$afterFingerprint = Get-DirectoryContentSha256 -Directory $nativeDirectory
$entry = [ordered] @{
    schemaVersion = 1
    recordedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
    elapsedSeconds = [Math]::Round(((Get-Date) - $started).TotalSeconds, 3)
    nativeDirectory = $nativeDirectory
    nativeFingerprint = $afterFingerprint
    evidenceOutput = $evidenceOutput
    evidenceSha256 = Get-FileSha256 $evidenceOutput
    arguments = @($RuntimeArguments)
}
[IO.File]::WriteAllText(
    $entryPath,
    ($entry | ConvertTo-Json -Depth 5) + [Environment]::NewLine,
    [Text.UTF8Encoding]::new($false))
Write-Output ('runtime acceptance cache updated: ' + $entryPath)
