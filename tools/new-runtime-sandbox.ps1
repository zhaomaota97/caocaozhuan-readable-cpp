param(
    [Parameter(Mandatory = $true)]
    [string] $SourceDirectory,
    [Parameter(Mandatory = $true)]
    [string] $DestinationRoot
)

$ErrorActionPreference = 'Stop'

$source = (Resolve-Path -LiteralPath $SourceDirectory).Path
$destination = [System.IO.Path]::GetFullPath($DestinationRoot)
if (Test-Path -LiteralPath $destination) {
    throw ('runtime sandbox already exists: ' + $destination)
}

$native = Join-Path $destination 'native'
$work = Join-Path $destination 'work'
[void] (New-Item -ItemType Directory -Path $native -Force)
[void] (New-Item -ItemType Directory -Path $work -Force)

$savePattern = '^Sv\d{2}[DES]\.E5S$'
$mutablePattern = '^(Svcmn\.E5S|AutoDLL\.ini)$'
foreach ($file in Get-ChildItem -LiteralPath $source -File -Force) {
    $target = Join-Path $native $file.Name
    if ($file.Name -match $savePattern -or $file.Name -match $mutablePattern) {
        Copy-Item -LiteralPath $file.FullName -Destination $target
    } else {
        try {
            [void] (New-Item -ItemType HardLink -Path $target `
                -Target $file.FullName)
        } catch {
            Copy-Item -LiteralPath $file.FullName -Destination $target
        }
    }
}

foreach ($file in Get-ChildItem -LiteralPath $native -File -Force |
        Where-Object {
            $_.Name -match $savePattern -or $_.Name -match $mutablePattern
        }) {
    Copy-Item -LiteralPath $file.FullName `
        -Destination (Join-Path $work $file.Name)
}

[pscustomobject] @{
    Root = $destination
    NativeDirectory = $native
    WorkingDirectory = $work
}
