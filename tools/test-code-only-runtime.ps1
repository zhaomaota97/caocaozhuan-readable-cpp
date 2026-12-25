[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [ValidateRange(10, 300)]
    [int] $TimeoutSeconds = 90
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$executablePath = (Resolve-Path -LiteralPath $Executable).Path
$imagePath = (Resolve-Path -LiteralPath $Image).Path
$nativeDirectoryPath = (Resolve-Path -LiteralPath $NativeDirectory).Path
$backgroundLauncher = Join-Path $PSScriptRoot 'run-desktop-background.ps1'
$windowAudit = Join-Path $PSScriptRoot 'audit-hidden-windows.ps1'
$controlInvoker = Join-Path $PSScriptRoot 'invoke-hidden-desktop-control.ps1'
$audioMuter = Join-Path $PSScriptRoot 'mute-process-audio.ps1'
$musicHelperPath = Join-Path $nativeDirectoryPath 'Mp3SERV.DAT'

$gameProcessId = 0
$audioWatcherProcessId = 0
$desktopName = $null

function Get-GameWindows {
    if ($gameProcessId -eq 0) { return '' }
    if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
        return ''
    }
    return (& $windowAudit -ProcessId $gameProcessId `
        -DesktopPrefix $desktopName | Out-String)
}

function Wait-ForGameState {
    param(
        [Parameter(Mandatory = $true)]
        [scriptblock] $Predicate,
        [Parameter(Mandatory = $true)]
        [string] $Description
    )
    $deadline = (Get-Date).AddSeconds($TimeoutSeconds)
    do {
        if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
            throw "game exited while waiting for $Description"
        }
        $windows = Get-GameWindows
        if (& $Predicate $windows) { return $windows }
        Start-Sleep -Milliseconds 250
    } while ((Get-Date) -lt $deadline)
    throw "timed out waiting for $Description"
}

try {
    $launchLines = & $backgroundLauncher `
        -Executable $executablePath `
        -WorkingDirectory $root `
        $imagePath `
        --native-dir $nativeDirectoryPath `
        --start `
        --reject-native-code `
        --trace
    $gameProcessId = [int] ($launchLines |
        Where-Object { $_ -match '^\d+$' } |
        Select-Object -First 1)
    $desktopName = $launchLines |
        Where-Object { $_ -match '^Desktop name: (.+)$' } |
        Select-Object -First 1 |
        ForEach-Object { $Matches[1] }
    $audioWatcherProcessId = [int] ($launchLines |
        Where-Object { $_ -match '^Audio watcher PID: (\d+)$' } |
        Select-Object -First 1 |
        ForEach-Object { $Matches[1] })
    if ($gameProcessId -le 0 -or [string]::IsNullOrEmpty($desktopName)) {
        throw 'background launcher did not return a game process and desktop'
    }

    $commandLine = (Get-CimInstance Win32_Process |
        Where-Object { $_.ProcessId -eq $gameProcessId } |
        Select-Object -ExpandProperty CommandLine -ErrorAction Stop)
    if ($commandLine -notmatch '(?:^|\s)--mute(?:\s|$)') {
        throw 'background game was not launched with --mute'
    }
    if ($commandLine -notmatch '(?:^|\s)--reject-native-code(?:\s|$)') {
        throw 'background game did not enable code-only enforcement'
    }

    [void] (Wait-ForGameState {
        param($windows)
        $windows -match 'id=1027 class=Button .* visible=True'
    } 'the title menu')

    $invokeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 1027 `
        -Message 0x00F5)
    if (-not ($invokeLines | Where-Object { "$_" -match '^\d+$' })) {
        throw "start-new-game command failed: $($invokeLines -join '; ')"
    }

    $stageWindows = Wait-ForGameState {
        param($windows)
        $windows -notmatch 'id=1027 class=Button .* visible=True' -and
            $windows -match 'class=HexTurnName title= visible=True'
    } 'the first stage after starting a new game'

    $musicProcesses = @(Get-CimInstance Win32_Process |
        Where-Object {
            $_.Name -eq 'Mp3SERV.DAT' -and
            $_.ExecutablePath -eq $musicHelperPath
        })
    if ($musicProcesses.Count -ne 0) {
        throw 'muted runtime started Mp3SERV.DAT'
    }

    $audioResult = (& $audioMuter `
        -ProcessId $gameProcessId `
        -WaitSeconds 2 `
        -AllowNoSession | Out-String)
    if ($LASTEXITCODE -ne 0 -or
            $audioResult -notmatch 'No active audio session|Muted [1-9]') {
        throw "audio mute verification failed: $audioResult"
    }

    $stageVisible = $stageWindows -match 'class=HexTurnName title= visible=True'
    if (-not $stageVisible) {
        throw 'first-stage turn display is not visible'
    }

    $runtimeTraceLog = Get-ChildItem `
        -LiteralPath (Join-Path $root 'build-win32\background-logs') `
        -Filter '*.audio-mute-pid.txt' |
        Where-Object {
            (Get-Content -LiteralPath $_.FullName -Raw -ErrorAction SilentlyContinue).Trim() -eq
                [string] $gameProcessId
        } |
        Sort-Object LastWriteTime -Descending |
        Select-Object -First 1
    if ($null -eq $runtimeTraceLog) {
        throw 'cannot locate the runtime trace for the launched game'
    }
    $traceToken = $runtimeTraceLog.Name.Substring(
        0, $runtimeTraceLog.Name.IndexOf('.', [StringComparison]::Ordinal))
    $tracePath = Join-Path $runtimeTraceLog.DirectoryName "$traceToken.hidden-stderr.log"
    if (-not (Test-Path -LiteralPath $tracePath)) {
        throw 'runtime trace output is missing'
    }
    $traceText = Get-Content -LiteralPath $tracePath -Raw
    if ($traceText -match 'native-exception code=c0000005') {
        throw 'trace instrumentation encountered an access violation'
    }
    if ($traceText -notmatch 'readable code-only mode: protected') {
        throw 'runtime trace does not prove native executable protection'
    }

    Write-Output 'PASS: readable code-only runtime reached the first stage'
    Write-Output "  process: $gameProcessId"
    Write-Output "  desktop: $desktopName"
    Write-Output '  mute: enforced'
    Write-Output '  native executable sections: read-only'
    Write-Output '  tracing: stable'
    Write-Output '  audio session: absent or muted'
    Write-Output '  music helper: not started'
} finally {
    if ($gameProcessId -gt 0) {
        Stop-Process -Id $gameProcessId -Force -ErrorAction SilentlyContinue
    }
    if ($audioWatcherProcessId -gt 0) {
        Stop-Process -Id $audioWatcherProcessId -Force -ErrorAction SilentlyContinue
    }
    Get-CimInstance Win32_Process |
        Where-Object {
            $_.Name -eq 'Mp3SERV.DAT' -and
            $_.ExecutablePath -eq $musicHelperPath
        } |
        ForEach-Object {
            Stop-Process -Id $_.ProcessId -Force -ErrorAction SilentlyContinue
        }
}
