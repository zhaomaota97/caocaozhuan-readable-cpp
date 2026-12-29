[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [switch] $Deep,
    [switch] $NoCache,
    [string] $EvidenceOutput = '',
    [string] $OriginalTrace =
        'verification\original-slot10-entry-fields-v32.jsonl',
    [string] $CacheDirectory = 'build-win32\slot10-gate-cache'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$expectedPrefix = if ($Deep) {
    '02,00,10,47,08,39,48,48,48,48,48,48,28,35,09,24,23,52,20'
} else {
    '02,00,10,47,08,39'
}
if ([string]::IsNullOrWhiteSpace($EvidenceOutput)) {
    $EvidenceOutput = if ($Deep) {
        'verification\load-slot-9-runtime.json'
    } else {
        'verification\load-slot-9-runtime-fast.json'
    }
}

function Resolve-RootPath {
    param([Parameter(Mandatory = $true)] [string] $Path)
    $candidate = if ([IO.Path]::IsPathRooted($Path)) {
        $Path
    } else {
        Join-Path $root $Path
    }
    return (Resolve-Path -LiteralPath $candidate).Path
}

function Resolve-OutputPath {
    param([Parameter(Mandatory = $true)] [string] $Path)
    $candidate = if ([IO.Path]::IsPathRooted($Path)) {
        $Path
    } else {
        Join-Path $root $Path
    }
    return [IO.Path]::GetFullPath($candidate)
}

function Get-FileSha256 {
    param([Parameter(Mandatory = $true)] [string] $Path)
    return (Get-FileHash -LiteralPath $Path -Algorithm SHA256).
        Hash.ToLowerInvariant()
}

function Get-TextSha256 {
    param([AllowEmptyString()] [string] $Text)
    $algorithm = [Security.Cryptography.SHA256]::Create()
    try {
        $bytes = [Text.Encoding]::UTF8.GetBytes($Text)
        return ([BitConverter]::ToString($algorithm.ComputeHash($bytes))).
            Replace('-', '').ToLowerInvariant()
    } finally {
        $algorithm.Dispose()
    }
}

function Get-SourceFingerprint {
    $head = ((& git -C $root rev-parse HEAD) | Out-String).Trim()
    if ($LASTEXITCODE -ne 0) {
        throw 'could not resolve the repository revision'
    }
    $tracked = ((& git -C $root -c core.autocrlf=false `
        diff --binary HEAD -- CMakeLists.txt src include 2>$null) |
        Out-String)
    if ($LASTEXITCODE -ne 0) {
        throw 'could not fingerprint tracked source changes'
    }
    $untrackedLines = @(& git -C $root ls-files --others `
        --exclude-standard -- CMakeLists.txt src include | Sort-Object)
    if ($LASTEXITCODE -ne 0) {
        throw 'could not fingerprint untracked source files'
    }
    $untracked = [Text.StringBuilder]::new()
    foreach ($relative in $untrackedLines) {
        $absolute = Join-Path $root $relative
        if (-not (Test-Path -LiteralPath $absolute -PathType Leaf)) { continue }
        [void] $untracked.Append($relative)
        [void] $untracked.Append(':')
        [void] $untracked.Append((Get-FileSha256 -Path $absolute))
        [void] $untracked.Append("`n")
    }
    return Get-TextSha256 -Text (
        $head + "`n" + $tracked + "`n" + $untracked.ToString())
}

$executablePath = Resolve-RootPath $Executable
$imagePath = Resolve-RootPath $Image
$nativeDirectoryPath = Resolve-RootPath $NativeDirectory
$nativeExecutablePath = Join-Path $nativeDirectoryPath 'Ekd5.exe'
$evidencePath = Resolve-OutputPath $EvidenceOutput
$originalTracePath = Resolve-RootPath $OriginalTrace
$hostLibraryPath = Join-Path $root `
    'build-win32\Release\caocao_readable_host.dll'

$artifactHashes = [ordered] @{}
foreach ($entry in @(
        @('executable', $executablePath),
        @('hostLibrary', $hostLibraryPath),
        @('image', $imagePath),
        @('nativeExecutable', $nativeExecutablePath),
        @('originalTrace', $originalTracePath))) {
    $name = $entry[0]
    $path = $entry[1]
    if (-not (Test-Path -LiteralPath $path -PathType Leaf)) {
        throw "slot10 gate input is missing: $path"
    }
    $artifactHashes[$name] = Get-FileSha256 -Path $path
}

$runnerHashes = [Text.StringBuilder]::new()
$runnerFiles = @(Get-ChildItem -LiteralPath $PSScriptRoot -File |
    Where-Object { $_.Extension -in '.ps1', '.psm1', '.psd1' } |
    Sort-Object Name)
foreach ($runnerFile in $runnerFiles) {
    [void] $runnerHashes.Append($runnerFile.Name)
    [void] $runnerHashes.Append(':')
    [void] $runnerHashes.Append((Get-FileSha256 -Path $runnerFile.FullName))
    [void] $runnerHashes.Append("`n")
}

$cacheKeyDocument = [ordered] @{
    schemaVersion = 3
    sourceFingerprint = Get-SourceFingerprint
    runnerFingerprint = Get-TextSha256 -Text $runnerHashes.ToString()
    deep = [bool] $Deep
    loadSlotIndex = 9
    expectedCommandPrefix = $expectedPrefix
    artifacts = $artifactHashes
}
$cacheKey = Get-TextSha256 -Text (
    $cacheKeyDocument | ConvertTo-Json -Compress -Depth 4)
$cacheRoot = if ([IO.Path]::IsPathRooted($CacheDirectory)) {
    $CacheDirectory
} else {
    Join-Path $root $CacheDirectory
}
$cachePath = Join-Path $cacheRoot ($cacheKey + '.json')
$cacheEvidencePath = Join-Path $cacheRoot ($cacheKey + '.evidence.json')

if (-not $NoCache -and
        (Test-Path -LiteralPath $cachePath -PathType Leaf) -and
        (Test-Path -LiteralPath $cacheEvidencePath -PathType Leaf)) {
    $cached = Get-Content -LiteralPath $cachePath -Raw | ConvertFrom-Json
    if ($cached.result -eq 'pass' -and
            $cached.key -eq $cacheKey) {
        $evidenceDirectory = Split-Path -Parent $evidencePath
        [void] [IO.Directory]::CreateDirectory($evidenceDirectory)
        [IO.File]::WriteAllText(
            $evidencePath,
            [IO.File]::ReadAllText($cacheEvidencePath),
            [Text.UTF8Encoding]::new($false))
        $gateProfile = if ($Deep) { 'deep' } else { 'fast' }
        Write-Output ('slot10 gate cache hit: {0}' -f $cacheKey)
        Write-Output ('PASS: slot10 resume ({0})' -f $gateProfile)
        exit 0
    }
}

& (Join-Path $PSScriptRoot 'test-code-only-runtime.ps1') `
    -Executable $Executable `
    -Image $Image `
    -NativeDirectory $NativeDirectory `
    -ExerciseLoadedBattle `
    -LoadedCheckpointOnly `
    -LoadSlotIndex 9 `
    -TimeoutSeconds 30 `
    -LoadedCheckpointWaitSeconds 8 `
    -ExpectedLoadedCommandPrefix $expectedPrefix `
    -EvidenceOutput $EvidenceOutput
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
if ($Deep) {
    & (Join-Path $PSScriptRoot 'compare-slot10-trace.ps1') `
        -OriginalTrace $OriginalTrace `
        -RuntimeEvidence $EvidenceOutput
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}

if (-not $NoCache) {
    if (-not (Test-Path -LiteralPath $evidencePath -PathType Leaf)) {
        throw "slot10 gate passed without evidence: $evidencePath"
    }
    [void] [IO.Directory]::CreateDirectory($cacheRoot)
    $cacheDocument = [ordered] @{
        schemaVersion = 1
        result = 'pass'
        key = $cacheKey
        recordedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
        cacheKeyDocument = $cacheKeyDocument
    }
    [IO.File]::WriteAllText(
        $cacheEvidencePath,
        [IO.File]::ReadAllText($evidencePath),
        [Text.UTF8Encoding]::new($false))
    [IO.File]::WriteAllText(
        $cachePath,
        ($cacheDocument | ConvertTo-Json -Depth 8) + [Environment]::NewLine,
        [Text.UTF8Encoding]::new($false))
}
