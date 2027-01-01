[CmdletBinding(PositionalBinding = $false)]
param(
    [Parameter(Mandatory = $true)]
    [string] $Executable,
    [Parameter(ValueFromRemainingArguments = $true)]
    [string[]] $GameArguments,
    [string] $WorkingDirectory,
    [switch] $InteractiveDesktop,
    [switch] $Offscreen
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
if (-not $WorkingDirectory) {
    $WorkingDirectory = $root
}
$resolvedWorkingDirectory = (Resolve-Path -LiteralPath $WorkingDirectory).Path
$logDirectory = Join-Path $root 'build-win32\background-logs'
New-Item -ItemType Directory -Force -Path $logDirectory | Out-Null
$launchToken = [guid]::NewGuid().ToString('N')
$desktopName = 'CaoCaoBackground-' + [guid]::NewGuid().ToString('N')
$stdout = Join-Path $logDirectory "$launchToken.stdout.log"
$stderr = Join-Path $logDirectory "$launchToken.stderr.log"
$muteStdout = Join-Path $logDirectory "$launchToken.audio-mute-stdout.log"
$muteStderr = Join-Path $logDirectory "$launchToken.audio-mute-stderr.log"
$muteReady = Join-Path $logDirectory "$launchToken.audio-mute-ready.txt"
$muteProcessIdFile = Join-Path $logDirectory "$launchToken.audio-mute-pid.txt"
$windowStdout = Join-Path $logDirectory "$launchToken.window-hide-stdout.log"
$windowStderr = Join-Path $logDirectory "$launchToken.window-hide-stderr.log"
$launcherStdout = Join-Path $logDirectory "$launchToken.hidden-stdout.log"
$launcherStderr = Join-Path $logDirectory "$launchToken.hidden-stderr.log"

$GameArguments = @($GameArguments | Where-Object { $null -ne $_ })

$resolvedExecutable = (Resolve-Path -LiteralPath $Executable).Path
$isMuteAwareHost = [IO.Path]::GetFileName($resolvedExecutable) -match
    '^caocao_(readable_)?remake\.exe$'
if ($isMuteAwareHost -and $GameArguments -notcontains '--mute') {
    $GameArguments += '--mute'
}

# Stop a music helper left behind by an earlier background run.
$nativeDirectory = $resolvedWorkingDirectory
for ($argumentIndex = 0; $argumentIndex -lt $GameArguments.Count;
        ++$argumentIndex) {
    if ($GameArguments[$argumentIndex] -eq '--native-dir' -and
            $argumentIndex + 1 -lt $GameArguments.Count) {
        $nativeDirectory = $GameArguments[$argumentIndex + 1]
        break
    }
}
if ([IO.Path]::IsPathRooted($nativeDirectory)) {
    $musicHelperPath = Join-Path $nativeDirectory 'Mp3SERV.DAT'
} else {
    $musicHelperPath = Join-Path $resolvedWorkingDirectory,
        (Join-Path $nativeDirectory 'Mp3SERV.DAT')
}
$musicHelperPath = [IO.Path]::GetFullPath($musicHelperPath)
Get-CimInstance Win32_Process |
    Where-Object { $_.Name -eq 'Mp3SERV.DAT' -and
        $_.ExecutablePath -eq $musicHelperPath } |
    ForEach-Object {
        Stop-Process -Id $_.ProcessId -Force -ErrorAction Stop
    }

$processName = [System.IO.Path]::GetFileNameWithoutExtension(
    $resolvedExecutable)
Get-CimInstance Win32_Process -Filter "Name = '$processName.exe'" |
    Where-Object { $_.ExecutablePath -eq $resolvedExecutable } |
    ForEach-Object { Stop-Process -Id $_.ProcessId -Force -ErrorAction Stop }

$audioWatcherArguments = @(
    '-NoProfile', '-ExecutionPolicy', 'Bypass',
    '-File', (Join-Path $PSScriptRoot 'mute-process-audio.ps1'),
    '-ProcessIdFile', $muteProcessIdFile, '-Continuous',
    '-AllowNoSession',
    '-PollMilliseconds', '50',
    '-ReadyFile', $muteReady
)
$audioWatcherArguments += @('-WatchDirectory', $nativeDirectory)
$previousMuteEnvironment = $env:CAOCAO_MUTE_AUDIO
$env:CAOCAO_MUTE_AUDIO = '1'
$audioWatcher = Start-Process -FilePath 'powershell.exe' `
    -ArgumentList $audioWatcherArguments `
    -WorkingDirectory $resolvedWorkingDirectory -WindowStyle Hidden -PassThru `
    -RedirectStandardOutput $muteStdout -RedirectStandardError $muteStderr

try {
$readyDeadline = (Get-Date).AddSeconds(10)
while (-not (Test-Path -LiteralPath $muteReady)) {
    if ($audioWatcher.HasExited) {
        $errorText = Get-Content -LiteralPath $muteStderr `
            -Raw -ErrorAction SilentlyContinue
        throw "Audio watcher failed before game launch: $errorText"
    }
    if ((Get-Date) -ge $readyDeadline) {
        throw 'Audio watcher did not become ready before game launch.'
    }
    Start-Sleep -Milliseconds 25
}

if ($InteractiveDesktop) {
    $startParameters = @{
        FilePath = $resolvedExecutable
        WorkingDirectory = $resolvedWorkingDirectory
        WindowStyle = 'Hidden'
        PassThru = $true
        RedirectStandardOutput = $stdout
        RedirectStandardError = $stderr
    }
    if ($GameArguments.Count -ne 0) {
        $startParameters.ArgumentList = $GameArguments
    }
    $process = Start-Process @startParameters
} else {
    $encodedArguments = '|'
    if ($GameArguments.Count -ne 0) {
        $encodedArguments = @($GameArguments | ForEach-Object {
            [Convert]::ToBase64String([Text.Encoding]::UTF8.GetBytes($_))
        }) -join '|'
    }
    $desktopHost = Start-Process -FilePath 'powershell.exe' -ArgumentList @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', (Join-Path $PSScriptRoot 'launch-on-hidden-desktop.ps1'),
        '-Executable', $resolvedExecutable,
        '-ArgumentsBase64', $encodedArguments,
        '-WorkingDirectory', $resolvedWorkingDirectory,
        '-DesktopName', $desktopName, '-CreateDesktop'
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
Set-Content -LiteralPath $muteProcessIdFile -Value $process.Id -Encoding ASCII
} catch {
    Stop-Process -Id $audioWatcher.Id -Force -ErrorAction SilentlyContinue
    throw
} finally {
    if ($null -eq $previousMuteEnvironment) {
        Remove-Item Env:CAOCAO_MUTE_AUDIO -ErrorAction SilentlyContinue
    } else {
        $env:CAOCAO_MUTE_AUDIO = $previousMuteEnvironment
    }
}

$windowWatcher = $null
if ($InteractiveDesktop) {
    $windowWatcherArguments = @(
        '-NoProfile', '-ExecutionPolicy', 'Bypass',
        '-File', (Join-Path $PSScriptRoot 'hide-process-windows.ps1'),
        '-ProcessId', $process.Id, '-PollMilliseconds', '25'
    )
    if ($Offscreen) { $windowWatcherArguments += '-Offscreen' }
    $windowWatcher = Start-Process -FilePath 'powershell.exe' -ArgumentList $windowWatcherArguments `
        -WorkingDirectory $resolvedWorkingDirectory -WindowStyle Hidden -PassThru `
        -RedirectStandardOutput $windowStdout -RedirectStandardError $windowStderr
}

Write-Output $process.Id
Write-Output "Desktop name: $desktopName"
Write-Output "Audio watcher PID: $($audioWatcher.Id)"
if ($null -ne $windowWatcher) {
    Write-Output "Window watcher PID: $($windowWatcher.Id)"
} else {
    Write-Output 'Window watcher PID: not required on an isolated desktop'
}
