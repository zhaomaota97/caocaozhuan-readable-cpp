param(
    [Parameter(Mandatory = $true)]
    [string] $Executable,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $GameArguments
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$logDirectory = Join-Path $root 'build-win32\background-logs'
New-Item -ItemType Directory -Force -Path $logDirectory | Out-Null
$stdout = Join-Path $logDirectory 'stdout.log'
$stderr = Join-Path $logDirectory 'stderr.log'
Remove-Item -LiteralPath $stdout, $stderr -ErrorAction SilentlyContinue

$GameArguments = @($GameArguments)
if ($GameArguments -notcontains '--mute') {
    $GameArguments += '--mute'
}

$process = Start-Process -FilePath $Executable -ArgumentList $GameArguments `
    -WorkingDirectory $root -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $stdout -RedirectStandardError $stderr

& (Join-Path $PSScriptRoot 'mute-process-audio.ps1') `
    -ProcessId $process.Id -WaitSeconds 5 -AllowNoSession | Out-Null

Write-Output $process.Id
