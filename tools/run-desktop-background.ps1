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
$muteStdout = Join-Path $logDirectory 'audio-mute-stdout.log'
$muteStderr = Join-Path $logDirectory 'audio-mute-stderr.log'
Remove-Item -LiteralPath $stdout, $stderr -ErrorAction SilentlyContinue

$GameArguments = @($GameArguments)
if ($GameArguments -notcontains '--mute') {
    $GameArguments += '--mute'
}

$resolvedExecutable = (Resolve-Path -LiteralPath $Executable).Path
$processName = [System.IO.Path]::GetFileNameWithoutExtension(
    $resolvedExecutable)
Get-CimInstance Win32_Process -Filter "Name = '$processName.exe'" |
    Where-Object { $_.ExecutablePath -eq $resolvedExecutable } |
    ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction Stop }

$process = Start-Process -FilePath $resolvedExecutable -ArgumentList $GameArguments `
    -WorkingDirectory $root -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $stdout -RedirectStandardError $stderr

$audioWatcher = Start-Process -FilePath 'powershell.exe' -ArgumentList @(
    '-NoProfile', '-ExecutionPolicy', 'Bypass',
    '-File', (Join-Path $PSScriptRoot 'mute-process-audio.ps1'),
    '-ProcessId', $process.Id, '-Continuous', '-AllowNoSession'
) -WorkingDirectory $root -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $muteStdout -RedirectStandardError $muteStderr

Write-Output $process.Id
Write-Output "Audio watcher PID: $($audioWatcher.Id)"
