[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [string] $EvidenceOutput = 'verification\load-slot-9-runtime.json'
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
& (Join-Path $PSScriptRoot 'test-code-only-runtime.ps1') `
    -Executable $Executable `
    -Image $Image `
    -NativeDirectory $NativeDirectory `
    -ExerciseLoadedBattle `
    -LoadedCheckpointOnly `
    -LoadSlotIndex 9 `
    -TimeoutSeconds 30 `
    -LoadedCheckpointWaitSeconds 8 `
    -ExpectedLoadedCommandPrefix '02,00,10,47,08,39' `
    -EvidenceOutput $EvidenceOutput
if ($LASTEXITCODE -ne 0) { exit $LASTEXITCODE }
