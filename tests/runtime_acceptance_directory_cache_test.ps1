$ErrorActionPreference = 'Stop'

$repository = Split-Path -Parent $PSScriptRoot
$sourcePath = Join-Path $repository 'tools\invoke-runtime-acceptance.ps1'
$tokens = $null
$errors = $null
$ast = [Management.Automation.Language.Parser]::ParseFile(
    $sourcePath, [ref] $tokens, [ref] $errors)
if ($errors.Count -ne 0) {
    throw ('acceptance runner does not parse: ' + ($errors -join '; '))
}

$required = @(
    'Get-DirectoryFingerprintCachePath',
    'Get-DirectoryContentSha256'
)
foreach ($name in $required) {
    $definition = $ast.FindAll({
        param($node)
        $node -is [Management.Automation.Language.FunctionDefinitionAst] -and
            $node.Name -eq $name
    }, $true) | Select-Object -First 1
    if ($null -eq $definition) {
        throw ('acceptance runner is missing ' + $name)
    }
    Invoke-Expression $definition.Extent.Text
}

$testRoot = Join-Path $repository (
    'build-win32\test-runtime-acceptance-directory-cache\' +
    [guid]::NewGuid().ToString('N'))
$dataRoot = Join-Path $testRoot 'data'
$cacheRoot = Join-Path $testRoot 'cache'
try {
    [void] [IO.Directory]::CreateDirectory($dataRoot)
    $firstPath = Join-Path $dataRoot 'first.bin'
    $secondPath = Join-Path $dataRoot 'nested\second.bin'
    [void] [IO.Directory]::CreateDirectory((Split-Path -Parent $secondPath))
    [IO.File]::WriteAllText($firstPath, 'first-content')
    [IO.File]::WriteAllText($secondPath, 'second-content')

    $cold = Get-DirectoryContentSha256 $dataRoot
    if ($cold -notmatch '^[0-9a-f]{64}$') {
        throw 'cold directory fingerprint is invalid'
    }
    $cachePath = Get-DirectoryFingerprintCachePath $dataRoot
    if (-not (Test-Path -LiteralPath $cachePath -PathType Leaf)) {
        throw 'directory fingerprint cache was not persisted'
    }

    # A warm lookup must rely on the metadata manifest rather than rereading
    # file bodies. Holding the file without read sharing makes that explicit.
    $lock = [IO.File]::Open(
        $firstPath, [IO.FileMode]::Open, [IO.FileAccess]::ReadWrite,
        [IO.FileShare]::None)
    try {
        $warm = Get-DirectoryContentSha256 $dataRoot
    } finally {
        $lock.Dispose()
    }
    if ($warm -ne $cold) {
        throw 'warm directory fingerprint changed unexpectedly'
    }

    [IO.File]::WriteAllText($firstPath, 'FIRST-CONTENT')
    [IO.File]::SetLastWriteTimeUtc(
        $firstPath, [IO.File]::GetLastWriteTimeUtc($firstPath).AddSeconds(2))
    $changed = Get-DirectoryContentSha256 $dataRoot
    if ($changed -eq $cold -or $changed -notmatch '^[0-9a-f]{64}$') {
        throw 'changed file did not invalidate the directory fingerprint'
    }
    $changedWarm = Get-DirectoryContentSha256 $dataRoot
    if ($changedWarm -ne $changed) {
        throw 'changed directory fingerprint was not reusable'
    }

    Write-Output 'PASS: runtime acceptance directory cache'
} finally {
    $resolvedTestRoot = [IO.Path]::GetFullPath($testRoot)
    $resolvedBuildRoot = [IO.Path]::GetFullPath(
        (Join-Path $repository 'build-win32'))
    if ($resolvedTestRoot.StartsWith(
            $resolvedBuildRoot + [IO.Path]::DirectorySeparatorChar,
            [StringComparison]::OrdinalIgnoreCase) -and
            (Test-Path -LiteralPath $resolvedTestRoot -PathType Container)) {
        Remove-Item -LiteralPath $resolvedTestRoot -Recurse -Force
    }
}
