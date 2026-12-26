[CmdletBinding()]
param(
    [string] $Executable = '.\build-win32\Release\caocao_readable_remake.exe',
    [string] $Image = '.\build\native-image\Ekd5.image.bin',
    [Parameter(Mandatory = $true)]
    [string] $NativeDirectory,
    [ValidateRange(10, 300)]
    [int] $TimeoutSeconds = 90,
    [switch] $ExerciseStory,
    [switch] $ExerciseStoryChoice,
    [ValidateRange(1, 240)]
    [int] $StoryClicks = 24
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

if ($ExerciseStoryChoice -and -not $ExerciseStory) {
    throw 'ExerciseStoryChoice requires ExerciseStory'
}

$gameProcessId = 0
$gameProcess = $null
$audioWatcherProcessId = 0
$desktopName = $null

function Get-GameExitCode {
    if ($null -eq $gameProcess) { return $null }
    $gameProcess.Refresh()
    if ($gameProcess.HasExited) { return $gameProcess.ExitCode }
    return $null
}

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
    $gameProcess = [System.Diagnostics.Process]::GetProcessById($gameProcessId)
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
    $tracePath = Join-Path $runtimeTraceLog.DirectoryName `
        ($traceToken + '.hidden-stderr.log')

    function Get-RuntimeTraceText {
        if (-not (Test-Path -LiteralPath $tracePath)) { return '' }
        return [string] (Get-Content -LiteralPath $tracePath -Raw `
            -ErrorAction SilentlyContinue)
    }

    function Invoke-StoryMouseClick {
        param(
            [int] $X = 0x140,
            [int] $Y = 0xDC
        )
        $packedPosition = (($Y -band 0xffff) -shl 16) -bor
            ($X -band 0xffff)
        $mouseDownLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0201 `
            -WParam 1 `
            -LParam $packedPosition `
            -Activate)
        if (-not ($mouseDownLines | Where-Object { $_ -match '^\d+$' })) {
            throw ('story mouse-down command failed: ' +
                ($mouseDownLines -join '; '))
        }
        Start-Sleep -Milliseconds 150
        $mouseUpLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0202 `
            -WParam 0 `
            -LParam $packedPosition)
        if (-not ($mouseUpLines | Where-Object { $_ -match '^\d+$' })) {
            throw ('story mouse-up command failed: ' +
                ($mouseUpLines -join '; '))
        }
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

    if ($ExerciseStory) {
        $storyDeadline = (Get-Date).AddSeconds($TimeoutSeconds)
        $storyTrace = ''
        do {
            if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                throw 'game exited while waiting for story interaction'
            }
            $storyTrace = Get-RuntimeTraceText
            if ($storyTrace -match 'hover-wait phase=begin') { break }
            Start-Sleep -Milliseconds 200
        } while ((Get-Date) -lt $storyDeadline)
        if ($storyTrace -notmatch 'hover-wait phase=begin') {
            throw 'timed out waiting for the first story interaction'
        }

        $storyChoiceCount = 0
        for ($storyClick = 1; $storyClick -le $StoryClicks; ++$storyClick) {
            if ($env:CAOCAO_GATE_PAUSE_BEFORE_STORY_CLICK -and
                    [int] $env:CAOCAO_GATE_PAUSE_BEFORE_STORY_CLICK -eq
                    $storyClick) {
                $pauseSeconds = if ($env:CAOCAO_GATE_PRE_CLICK_PAUSE_SECONDS) {
                    [int] $env:CAOCAO_GATE_PRE_CLICK_PAUSE_SECONDS
                } else {
                    60
                }
                Write-Output ('story pre-click pause: click={0} pid={1} seconds={2}' -f
                    $storyClick, $gameProcessId, $pauseSeconds)
                Start-Sleep -Seconds $pauseSeconds
            }
            $beforeBegin = ([regex]::Matches(
                $storyTrace, 'hover-wait phase=begin')).Count
            $beforeComplete = ([regex]::Matches(
                $storyTrace, 'hover-wait phase=complete')).Count
            Invoke-StoryMouseClick

            $clickTimeoutSeconds = if ($env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS) {
                [int] $env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS
            } else {
                10
            }
            $clickDeadline = (Get-Date).AddSeconds($clickTimeoutSeconds)
            $readyForClick = $false
            $storyBoundary = $false
            do {
                if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                    throw ('game exited during story click ' + $storyClick +
                        ' exitCode=' + (Get-GameExitCode))
                }
                Start-Sleep -Milliseconds 100
                $storyTrace = [string] (Get-RuntimeTraceText)
                $afterBegin = ([regex]::Matches(
                    $storyTrace, 'hover-wait phase=begin')).Count
                $afterComplete = ([regex]::Matches(
                    $storyTrace, 'hover-wait phase=complete')).Count
                $completedAdvanced = $afterComplete -gt $beforeComplete
                $nextStarted = $afterBegin -gt $beforeBegin
                $lastComplete = ([string] $storyTrace).LastIndexOf(
                    'hover-wait phase=complete',
                    [StringComparison]::Ordinal)
                $storyTail = if ($lastComplete -ge 0) {
                    ([string] $storyTrace).Substring(
                        [int] $lastComplete)
                } else {
                    ''
                }
                $storyBoundary = $completedAdvanced -and -not $nextStarted -and
                    $storyTail -match (
                        '(?s)sequence-command code=23 .*' +
                        'sequence-command code=24 .*' +
                        'sequence-command code=12 ')
                $readyForClick = $completedAdvanced -and $nextStarted
            } while (-not $readyForClick -and -not $storyBoundary -and
                (Get-Date) -lt $clickDeadline)
            if ($storyBoundary) {
                Write-Output ('story boundary reached: clicks={0} complete={1}' -f
                    $storyClick, $afterComplete)
                if (-not $ExerciseStoryChoice) {
                    Get-GameWindows
                }
                if ($ExerciseStoryChoice) {
                    $choiceReadyDeadline = (Get-Date).AddSeconds(10)
                    do {
                        $storyTrace = Get-RuntimeTraceText
                        if ($storyTrace -match 'dialog-action-query rows=') { break }
                        Start-Sleep -Milliseconds 50
                    } while ((Get-Date) -lt $choiceReadyDeadline)
                    if ($storyTrace -notmatch 'dialog-action-query rows=') {
                        throw 'first story choice did not finish drawing'
                    }
                    $beforeSequenceCommands = ([regex]::Matches(
                        $storyTrace, 'sequence-command code=')).Count
                    Start-Sleep -Milliseconds 100
                    Invoke-StoryMouseClick -X 0x140 -Y 0xD2
                    $choiceDeadline = (Get-Date).AddSeconds(15)
                    $choiceAdvanced = $false
                    do {
                        if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                            throw 'game exited while selecting the first story choice'
                        }
                        Start-Sleep -Milliseconds 100
                        $storyTrace = Get-RuntimeTraceText
                        $afterSequenceCommands = ([regex]::Matches(
                            $storyTrace, 'sequence-command code=')).Count
                        $choiceAdvanced = $afterSequenceCommands -gt
                            $beforeSequenceCommands
                    } while (-not $choiceAdvanced -and
                        (Get-Date) -lt $choiceDeadline)
                    if (-not $choiceAdvanced) {
                        throw 'first story choice did not resume the sequence'
                    }
                    Start-Sleep -Seconds 3
                    $storyTrace = Get-RuntimeTraceText
                    ++$storyChoiceCount
                    Write-Output ('story choice advanced: choice={0} commands={1}' -f
                        $storyChoiceCount, $afterSequenceCommands)
                    continue
                }
                break
            }
            if (-not $readyForClick) {
                throw ('story did not advance after click ' + $storyClick)
            }
            Write-Output ('story interaction advanced: click={0} begin={1} complete={2}' -f
                $storyClick, $afterBegin, $afterComplete)
        }

        if ($storyTrace -notmatch 'sequence-command code=14 ') {
            throw 'story trace does not contain the native action-text command'
        }
        if ($storyTrace -match 'native-exception ') {
            throw 'story trace contains a native exception'
        }
    }

    if ($env:CAOCAO_GATE_STAGE_PAUSE_SECONDS) {
        Start-Sleep -Seconds ([int] $env:CAOCAO_GATE_STAGE_PAUSE_SECONDS)
        Write-Output '--- STAGE WINDOWS AFTER PAUSE ---'
        Get-GameWindows
    }

    if ($env:CAOCAO_GATE_SEND_ADVANCE) {
        $advanceLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0102 `
            -WParam 0x20)
        if (-not ($advanceLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story advance command failed: $($advanceLines -join '; ')"
        }
        $mouseDownLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0201 `
            -WParam 1 `
            -LParam 0x00DC0140 `
            -Activate)
        if (-not ($mouseDownLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story mouse-down command failed: $($mouseDownLines -join '; ')"
        }
        Start-Sleep -Milliseconds 150
        $mouseUpLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0202 `
            -WParam 0 `
            -LParam 0x00DC0140)
        if (-not ($mouseUpLines | Where-Object { "$_" -match '^\d+$' })) {
            throw "story mouse-up command failed: $($mouseUpLines -join '; ')"
        }
        Start-Sleep -Seconds 3
        Write-Output '--- STAGE WINDOWS AFTER STORY ADVANCE ---'
        Get-GameWindows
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

    $runtimePath = if ($ExerciseStory) {
        'completed the first-stage story boundary'
    } else {
        'reached the first stage'
    }
    Write-Output ('PASS: readable code-only runtime ' + $runtimePath)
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
