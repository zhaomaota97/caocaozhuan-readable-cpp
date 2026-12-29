[CmdletBinding()]
param(
    [string] $OriginalTrace = 'verification\original-slot10-entry-fields-v32.jsonl',
    [string] $RuntimeEvidence = 'verification\load-slot-9-runtime.json',
    [ValidateRange(1, 256)]
    [int] $BytesPerCommand = 24
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$originalCandidate = if ([IO.Path]::IsPathRooted($OriginalTrace)) {
    $OriginalTrace
} else {
    Join-Path $root $OriginalTrace
}
$runtimeCandidate = if ([IO.Path]::IsPathRooted($RuntimeEvidence)) {
    $RuntimeEvidence
} else {
    Join-Path $root $RuntimeEvidence
}
$originalPath = (Resolve-Path -LiteralPath $originalCandidate).Path
$evidencePath = (Resolve-Path -LiteralPath $runtimeCandidate).Path

$originalCommands = [Collections.Generic.List[object]]::new()
$afterReset = $false
foreach ($line in Get-Content -LiteralPath $originalPath) {
    $payload = ($line | ConvertFrom-Json).message.payload
    if ($payload.type -eq 'sequence-fields-reset-leave') {
        $afterReset = $true
        $originalCommands.Clear()
        continue
    }
    if ($afterReset -and $payload.type -eq 'sequence-dispatch-enter') {
        $originalCommands.Add([pscustomobject] @{
            command = [int] $payload.command
            bytes = [int[]] $payload.commandBytes
            ordinal = [int] $payload.ordinal
        })
    }
}
if ($originalCommands.Count -eq 0) {
    throw 'original trace contains no commands after the sequence reset'
}

$evidence = Get-Content -LiteralPath $evidencePath -Raw | ConvertFrom-Json
$runtimeTrace = (Resolve-Path -LiteralPath (
    Join-Path $root $evidence.traceFile)).Path
$runtimeLines = Get-Content -LiteralPath $runtimeTrace
$resetLine = 0
for ($index = 0; $index -lt $runtimeLines.Count; ++$index) {
    if ($runtimeLines[$index] -match '^sequence-entry-count count=') {
        $resetLine = $index
    }
}
if ($resetLine -eq 0) {
    throw 'runtime trace contains no sequence reset'
}

$runtimeCommands = [Collections.Generic.List[object]]::new()
for ($index = $resetLine; $index -lt $runtimeLines.Count; ++$index) {
    $line = $runtimeLines[$index]
    if ($line -match '^sequence-command-bytes code=(?<code>[0-9a-fA-F]{2}) (?<bytes>.*)$') {
        $command = [Convert]::ToInt32($Matches['code'], 16)
        $payloadBytes = [Collections.Generic.List[int]]::new()
        $payloadBytes.Add($command)
        $payloadBytes.Add(0)
        foreach ($token in $Matches['bytes'].Split(' ')) {
            $payloadBytes.Add([Convert]::ToInt32($token, 16))
        }
        $runtimeCommands.Add([pscustomobject] @{
            command = $command
            bytes = [int[]] $payloadBytes.ToArray()
        })
    }
}
if ($runtimeCommands.Count -lt $originalCommands.Count) {
    throw ("runtime executed {0} commands after reset; original trace has {1}" -f
        $runtimeCommands.Count, $originalCommands.Count)
}

$comparedBytes = 0
for ($ordinal = 0; $ordinal -lt $originalCommands.Count; ++$ordinal) {
    $original = $originalCommands[$ordinal]
    $runtime = $runtimeCommands[$ordinal]
    if ($original.command -ne $runtime.command) {
        throw ("sequence command mismatch at ordinal {0}: original={1} runtime={2}" -f
            $ordinal, $original.command, $runtime.command)
    }
    $count = [Math]::Min(
        $BytesPerCommand,
        [Math]::Min($original.bytes.Count, $runtime.bytes.Count))
    for ($byteIndex = 0; $byteIndex -lt $count; ++$byteIndex) {
        if ($original.bytes[$byteIndex] -ne $runtime.bytes[$byteIndex]) {
            throw ("sequence byte mismatch at ordinal {0}, byte {1}: original={2} runtime={3}" -f
                $ordinal, $byteIndex, $original.bytes[$byteIndex],
                $runtime.bytes[$byteIndex])
        }
    }
    $comparedBytes += $count
}

Write-Output ("slot10 trace: {0} commands / {1} bytes matched" -f
    $originalCommands.Count, $comparedBytes)
