param(
    [Parameter(Mandatory = $true)]
    [string] $Executable,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $GameArguments,
    [string] $WorkingDirectory,
    [switch] $InteractiveDesktop
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (-not $WorkingDirectory) {
    $WorkingDirectory = $root
}
$resolvedWorkingDirectory = (Resolve-Path -LiteralPath $WorkingDirectory).Path
$logDirectory = Join-Path $root 'build-win32\background-logs'
New-Item -ItemType Directory -Force -Path $logDirectory | Out-Null
$stdout = Join-Path $logDirectory 'stdout.log'
$stderr = Join-Path $logDirectory 'stderr.log'
$muteStdout = Join-Path $logDirectory 'audio-mute-stdout.log'
$muteStderr = Join-Path $logDirectory 'audio-mute-stderr.log'
$windowStdout = Join-Path $logDirectory 'window-hide-stdout.log'
$windowStderr = Join-Path $logDirectory 'window-hide-stderr.log'
$launcherStdout = Join-Path $logDirectory 'hidden-desktop-stdout.log'
$launcherStderr = Join-Path $logDirectory 'hidden-desktop-stderr.log'
Remove-Item -LiteralPath $stdout, $stderr -ErrorAction SilentlyContinue
Remove-Item -LiteralPath $launcherStdout, $launcherStderr `
    -ErrorAction SilentlyContinue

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

if ($InteractiveDesktop) {
    $process = Start-Process -FilePath $resolvedExecutable `
        -ArgumentList $GameArguments -WorkingDirectory $resolvedWorkingDirectory `
        -WindowStyle Hidden -PassThru `
        -RedirectStandardOutput $stdout -RedirectStandardError $stderr
} else {
    $encodedArguments = @($GameArguments | ForEach-Object {
        [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($_))
    }) -join '|'
    $desktopHost = Start-Process -FilePath 'powershell.exe' -ArgumentList @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', (Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'),
        '-Executable', $resolvedExecutable,
        '-ArgumentsBase64', $encodedArguments,
        '-WorkingDirectory', $resolvedWorkingDirectory
    ) -WorkingDirectory $resolvedWorkingDirectory -WindowStyle Hidden -PassThru `
        -RedirectStandardOutput $launcherStdout `
        -RedirectStandardError $launcherStderr

    $processId = 0
    for ($attempt = 0; $attempt -lt 100 -and $processId -eq 0; ++$attempt) {
        Start-Sleep -Milliseconds 50
        if (Test-Path -LiteralPath $launcherStdout) {
            $line = Get-Content -LiteralPath $launcherStdout -TotalCount 1
            if ($line -match '^\d+$') {
                $processId = [int] $line
            }
        }
        if ($desktopHost.HasExited) { break }
    }
    if ($processId -eq 0) {
        $errorText = Get-Content -LiteralPath $launcherStderr `
            -Raw -ErrorAction SilentlyContinue
        throw "Hidden desktop launcher failed: $errorText"
    }
    $process = Get-Process -Id $processId
}

$audioWatcher = Start-Process -FilePath 'powershell.exe' -ArgumentList @(
    '-NoProfile', '-ExecutionPolicy', 'Bypass',
    '-File', (Join-Path $PSScriptRoot 'mute-process-audio.ps1'),
    '-ProcessId', $process.Id, '-Continuous', '-AllowNoSession'
) -WorkingDirectory $resolvedWorkingDirectory -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $muteStdout -RedirectStandardError $muteStderr

$windowWatcher = Start-Process -FilePath 'powershell.exe' -ArgumentList @(
    '-NoProfile', '-ExecutionPolicy', 'Bypass',
    '-File', (Join-Path $PSScriptRoot 'hide-process-windows.ps1'),
    '-ProcessId', $process.Id, '-PollMilliseconds', '25'
) -WorkingDirectory $resolvedWorkingDirectory -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $windowStdout -RedirectStandardError $windowStderr

Write-Output $process.Id
Write-Output "Audio watcher PID: $($audioWatcher.Id)"
Write-Output "Window watcher PID: $($windowWatcher.Id)"
