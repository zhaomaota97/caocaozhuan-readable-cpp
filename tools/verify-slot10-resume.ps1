[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [switch] $Deep,
    [string] $EvidenceOutput = ''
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
        -RuntimeEvidence $EvidenceOutput
    if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
}
