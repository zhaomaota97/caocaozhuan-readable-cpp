param(
    [Parameter(Mandatory = $true)]
    [string] $Executable,
    [UInt16] $Major = 4,
    [UInt16] $Minor = 0
)

$ErrorActionPreference = 'Stop'
$path = (Resolve-Path -LiteralPath $Executable).Path
$bytes = [IO.File]::ReadAllBytes($path)

if ($bytes.Length -lt 0x40) {
    throw "Not a PE file: $path"
}

$peOffset = [BitConverter]::ToInt32($bytes, 0x3c)
if ($peOffset -lt 0 -or $peOffset + 0x18 -gt $bytes.Length) {
    throw "Invalid PE header offset: $peOffset"
}
if ([Text.Encoding]::ASCII.GetString($bytes, $peOffset, 4) -ne "PE`0`0") {
    throw "Missing PE signature: $path"
}

$optional = $peOffset + 0x18
$magic = [BitConverter]::ToUInt16($bytes, $optional)
if ($magic -ne 0x10b -and $magic -ne 0x20b) {
    throw ('Unsupported PE optional-header magic: 0x{0:x4}' -f $magic)
}

function Write-U16([int] $offset, [UInt16] $value) {
    $pair = [BitConverter]::GetBytes($value)
    $bytes[$offset] = $pair[0]
    $bytes[$offset + 1] = $pair[1]
}

# PE32 and PE32+ share these offsets through the subsystem version fields.
Write-U16 ($optional + 40) $Major
Write-U16 ($optional + 42) $Minor
Write-U16 ($optional + 48) $Major
Write-U16 ($optional + 50) $Minor

[IO.File]::WriteAllBytes($path, $bytes)
