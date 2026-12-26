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
    [switch] $ExerciseUnitAction,
    [switch] $ExerciseMovement,
    [ValidateRange(1, 240)]
    [int] $StoryClicks = 240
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
if ($ExerciseUnitAction -and -not $ExerciseStory) {
    throw 'ExerciseUnitAction requires ExerciseStory'
}
if ($ExerciseMovement -and -not $ExerciseUnitAction) {
    throw 'ExerciseMovement requires ExerciseUnitAction'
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

    function Get-LatestStoryClickPoint {
        $trace = [string] (Get-RuntimeTraceText)
        if ([string]::IsNullOrEmpty($trace)) { return $null }
        $tailLength = [Math]::Min(4194304, $trace.Length)
        $traceTail = $trace.Substring($trace.Length - $tailLength)
        $matches = [regex]::Matches(
            $traceTail,
            '(?m)^dialog-action-query begin map=\d+x\d+ ' +
            'center=(?<x>\d+),(?<y>\d+) window=')
        if ($matches.Count -eq 0) { return $null }
        $match = $matches[$matches.Count - 1]
        return [pscustomobject] @{
            X = [int] $match.Groups['x'].Value
            Y = [int] $match.Groups['y'].Value
        }
    }

    function Invoke-StoryMouseClick {
        param(
            [Nullable[int]] $X = $null,
            [Nullable[int]] $Y = $null
        )
        if ($null -eq $X -or $null -eq $Y) {
            $point = Get-LatestStoryClickPoint
            if ($null -ne $point) {
                $X = $point.X
                $Y = $point.Y
            } else {
                $X = 0x140
                $Y = 0xDC
            }
        }
        $packedPosition = (($Y -band 0xffff) -shl 16) -bor
            ($X -band 0xffff)
        $clickLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -LParam $packedPosition `
            -LeftClick `
            -Post `
            -Activate)
        if (-not ($clickLines | Where-Object { "$_" -eq 'sent' })) {
            throw ('story mouse-click command failed: ' +
                ($clickLines -join '; '))
        }
    }

    function Get-LatestDialogActionQuery {
        param(
            [Parameter(Mandatory = $true)]
            [string] $TraceText
        )
        if ([string]::IsNullOrEmpty($TraceText)) { return $null }

        # Runtime traces can grow quickly. The current modal query and its
        # geometry are always at the tail, so avoid matching the whole file.
        # Native traces include pointer and rendering diagnostics. Keep enough
        # recent history that a modal query remains discoverable even while
        # the scene continues to render behind it.
        $tailLength = [Math]::Min(4194304, $TraceText.Length)
        $traceTail = $TraceText.Substring($TraceText.Length - $tailLength)
        $matches = [regex]::Matches(
            $traceTail,
            '(?m)^dialog-action-query rows=(?<rows>\d+) ' +
            'panel_x=(?<panelX>-?\d+) row0=(?<row0>\d+) ' +
            'row1=(?<row1>\d+) row2=(?<row2>\d+)\r?$')
        if ($matches.Count -eq 0) { return $null }

        $match = $matches[$matches.Count - 1]
        return [pscustomobject] @{
            Rows = [int] $match.Groups['rows'].Value
            PanelX = [int] $match.Groups['panelX'].Value
            Row0 = [int] $match.Groups['row0'].Value
            Row1 = [int] $match.Groups['row1'].Value
            Row2 = [int] $match.Groups['row2'].Value
        }
    }

    function Invoke-DialogFirstChoice {
        param(
            [Parameter(Mandatory = $true)]
            $Query
        )
        if ($null -eq $Query -or $Query.Rows -lt 1 -or $Query.PanelX -lt 0) {
            throw 'dialog action query has no clickable first row'
        }

        $beforeSequenceCommands = ([regex]::Matches(
            $storyTrace, 'sequence-command code=')).Count
        $beforeCampaignStages = ([regex]::Matches(
            $storyTrace, '(?m)^campaign-transition stage=')).Count
        $beforeHoverBegins = ([regex]::Matches(
            $storyTrace, 'hover-wait phase=begin')).Count
        $beforeDialogSelections = ([regex]::Matches(
            $storyTrace, 'dialog-action-query selected=')).Count
        $choiceX = $Query.PanelX + 24
        $choiceY = $Query.Row0 + 4
        Invoke-StoryMouseClick -X $choiceX -Y $choiceY

        $choiceDeadline = (Get-Date).AddSeconds(15)
        $choiceAdvanced = $false
        do {
            if (-not (Get-Process -Id $gameProcessId -ErrorAction SilentlyContinue)) {
                throw 'game exited while selecting a story choice'
            }
            Start-Sleep -Milliseconds 100
            $script:storyTrace = [string] (Get-RuntimeTraceText)
            $afterSequenceCommands = ([regex]::Matches(
                $script:storyTrace, 'sequence-command code=')).Count
            $afterCampaignStages = ([regex]::Matches(
                $script:storyTrace,
                '(?m)^campaign-transition stage=')).Count
            $afterHoverBegins = ([regex]::Matches(
                $script:storyTrace, 'hover-wait phase=begin')).Count
            $afterDialogSelections = ([regex]::Matches(
                $script:storyTrace, 'dialog-action-query selected=')).Count
            # A highlighted row is not proof that a choice was accepted. The
            # native script must resume, or a campaign transition must enter
            # its next page. Otherwise repeated clicks can select the same row
            # forever while the test mistakenly reports progress.
            $choiceAdvanced = $afterSequenceCommands -gt $beforeSequenceCommands -or
                $afterCampaignStages -gt $beforeCampaignStages -or
                $afterHoverBegins -gt $beforeHoverBegins
        } while (-not $choiceAdvanced -and (Get-Date) -lt $choiceDeadline)
        if (-not $choiceAdvanced) {
            throw ('story choice did not resume the sequence at ' +
                "panel_x=$($Query.PanelX) row0=$($Query.Row0) " +
                "click=$choiceX,$choiceY")
        }
        Start-Sleep -Seconds 3
        $script:storyTrace = Get-RuntimeTraceText
        $script:consumedDialogQueryCount = ([regex]::Matches(
            $script:storyTrace, 'dialog-action-query rows=')).Count
        Write-Output (('story choice advanced: x={0} y={1} commands={2} ' +
            'selected={3}') -f $choiceX, $choiceY,
            $afterSequenceCommands, $afterDialogSelections)
    }

    [void] (Wait-ForGameState {
        param($windows)
        $windows -match 'id=1027 class=Button .* visible=True'
    } 'the title menu')
    Write-Output 'runtime checkpoint: title menu ready'

    $invokeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 1027 `
        -Message 0x00F5)
    if (-not ($invokeLines | Where-Object { "$_" -match '^\d+$' })) {
        throw "start-new-game command failed: $($invokeLines -join '; ')"
    }
    Write-Output 'runtime checkpoint: start-new-game command sent'

    $stageWindows = Wait-ForGameState {
        param($windows)
        $windows -notmatch 'id=1027 class=Button .* visible=True' -and
            $windows -match 'class=HexTurnName title= visible=True'
    } 'the first stage after starting a new game'
    Write-Output 'runtime checkpoint: first stage ready'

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
        $storyTerminalReached = $false
        $script:consumedDialogQueryCount = 0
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
            $beforeDialogQueries = ([regex]::Matches(
                $storyTrace, 'dialog-action-query rows=')).Count
            $preClickDeadline = (Get-Date).AddSeconds(30)
            $preClickChoice = $null
            do {
                if ($beforeBegin -gt $beforeComplete) { break }
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited while waiting for the next story interaction'
                }
                Start-Sleep -Milliseconds 100
                $storyTrace = [string] (Get-RuntimeTraceText)
                $beforeBegin = ([regex]::Matches(
                    $storyTrace, 'hover-wait phase=begin')).Count
                $beforeComplete = ([regex]::Matches(
                    $storyTrace, 'hover-wait phase=complete')).Count
                $afterDialogQueries = ([regex]::Matches(
                    $storyTrace, 'dialog-action-query rows=')).Count
                if ($ExerciseStoryChoice -and
                        $afterDialogQueries -gt
                            $script:consumedDialogQueryCount) {
                    $candidate = Get-LatestDialogActionQuery `
                        -TraceText $storyTrace
                    if ($null -ne $candidate -and $candidate.Rows -ge 1) {
                        $preClickChoice = $candidate
                        break
                    }
                }
            } while ((Get-Date) -lt $preClickDeadline)
            if ($null -ne $preClickChoice) {
                Invoke-DialogFirstChoice -Query $preClickChoice
                ++$storyChoiceCount
                Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                --$storyClick
                continue
            }
            if ($beforeBegin -le $beforeComplete) {
                Write-Output (('story interaction boundary: no pending ' +
                    'hover-wait after click={0}') -f ($storyClick - 1))
                $storyTerminalReached = $true
                break
            }
            Invoke-StoryMouseClick
            $lastClickedWaitBegin = $beforeBegin
            $lastClickAt = Get-Date

            $clickTimeoutSeconds = if ($env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS) {
                [int] $env:CAOCAO_GATE_CLICK_TIMEOUT_SECONDS
            } else {
                90
            }
            $clickDeadline = (Get-Date).AddSeconds($clickTimeoutSeconds)
            $nextClickRetry = (Get-Date).AddSeconds(5)
            $progressBegin = $beforeBegin
            $progressComplete = $beforeComplete
            $progressDialogQueries = $beforeDialogQueries
            $readyForClick = $false
            $storyBoundary = $false
            $transitionBoundary = $false
            $nextNativeDialogCheck = Get-Date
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
                $afterDialogQueries = ([regex]::Matches(
                    $storyTrace, 'dialog-action-query rows=')).Count
                if ($afterBegin -gt $progressBegin -or
                        $afterComplete -gt $progressComplete -or
                        $afterDialogQueries -gt $progressDialogQueries) {
                    # A single player action can legitimately traverse a
                    # multi-page campaign transition with several native waits.
                    # Keep the click alive while native progress is observable.
                    $clickDeadline = (Get-Date).AddSeconds($clickTimeoutSeconds)
                    $progressBegin = $afterBegin
                    $progressComplete = $afterComplete
                    $progressDialogQueries = $afterDialogQueries
                }
                # Blocking campaign transitions can publish their next
                # interaction wait before a choice is rendered. Inspect new
                # choice queries even when a wait has already started.
                if ($ExerciseStoryChoice -and
                        $afterDialogQueries -gt
                            $script:consumedDialogQueryCount) {
                    $choiceTransitionCommandAt = ([string] $storyTrace).LastIndexOf(
                        'sequence-command code=10 ',
                        [StringComparison]::Ordinal)
                    $choiceTransitionResultAt = ([string] $storyTrace).LastIndexOf(
                        'sequence-result code=10 result=',
                        [StringComparison]::Ordinal)
                    if ($choiceTransitionCommandAt -gt $choiceTransitionResultAt -and
                            (Get-GameWindows) -match
                                'id=1287 class=Button .* visible=True') {
                        Write-Output (('transition action menu preceded choice: ' +
                            'closing with native cancel at click={0}') -f $storyClick)
                        $cancelLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1287 `
                            -Post `
                            -Activate)
                        if (-not ($cancelLines | Where-Object { $_ -eq 'sent' })) {
                            throw ('transition action menu cancel failed: ' +
                                ($cancelLines -join '; '))
                        }
                        $script:consumedDialogQueryCount = $afterDialogQueries
                        $progressDialogQueries = $afterDialogQueries
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        $lastClickAt = Get-Date
                        $nextNativeDialogCheck = (Get-Date).AddSeconds(1)
                        continue
                    }
                }
                if ($ExerciseStoryChoice) {
                    $choiceQuery = Get-LatestDialogActionQuery `
                        -TraceText $storyTrace
                    if ($afterDialogQueries -gt
                            $script:consumedDialogQueryCount -and
                            $null -ne $choiceQuery -and $choiceQuery.Rows -ge 1) {
                        Write-Output (('story choice appeared during click {0}: ' +
                            'panel_x={1} row0={2}') -f $storyClick,
                            $choiceQuery.PanelX, $choiceQuery.Row0)
                        Invoke-DialogFirstChoice -Query $choiceQuery
                        $beforeDialogQueries = ([regex]::Matches(
                            $script:storyTrace, 'dialog-action-query rows=')).Count
                        $progressDialogQueries = $beforeDialogQueries
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        ++$storyChoiceCount
                        Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                        continue
                    }
                }
                $lastComplete = ([string] $storyTrace).LastIndexOf(
                    'hover-wait phase=complete',
                    [StringComparison]::Ordinal)
                $storyTail = if ($lastComplete -ge 0) {
                    ([string] $storyTrace).Substring(
                        [int] $lastComplete)
                } else {
                    ''
                }
                $lastSequenceMarker = 'sequence-command code='
                $lastSequenceAt = ([string] $storyTrace).LastIndexOf(
                    $lastSequenceMarker, [StringComparison]::Ordinal)
                $lastSequenceCode = if ($lastSequenceAt -ge 0) {
                    $codeAt = $lastSequenceAt + $lastSequenceMarker.Length
                    ([string] $storyTrace).Substring(
                        [int] $codeAt, 2)
                } else {
                    ''
                }
                $lastTransitionCommandAt = ([string] $storyTrace).LastIndexOf(
                    'sequence-command code=10 ',
                    [StringComparison]::Ordinal)
                $lastTransitionResultAt = ([string] $storyTrace).LastIndexOf(
                    'sequence-result code=10 result=',
                    [StringComparison]::Ordinal)
                $transitionInProgress =
                    $lastTransitionCommandAt -gt $lastTransitionResultAt
                $storyBoundary = $completedAdvanced -and -not $nextStarted -and
                    $storyTail -match (
                        '(?s)sequence-command code=23 .*' +
                        'sequence-command code=24 .*' +
                        'sequence-command code=12 ')
                # A new interaction wait is sufficient evidence that the
                # previous click advanced the sequence. Some native scene
                # transitions start the next wait without emitting a trace
                # line for the previous completion count.
                # Command 0x10's campaign transition can expose the next
                # hover-wait before the transition handler has returned.
                # Clicking that early enters the subsequent script action while
                # the transition is still unwinding, which can open unrelated
                # native windows and make a valid story state appear stuck.
                $readyForClick = $nextStarted -and -not $transitionInProgress
                # Command 0x10 renders the blocking campaign transition flow.
                # Its command trace is emitted before the transition starts, so
                # absence of a new click wait is not evidence that the story
                # has ended. Wait for the native handler to publish its return
                # result instead of treating a quiet UI as a completed state.
                $transitionBoundary = $completedAdvanced -and -not $nextStarted -and
                    $lastSequenceCode -eq '10' -and
                    $storyTrace -match 'sequence-result code=10 result='
                if (-not $readyForClick -and -not $storyBoundary -and
                        -not $transitionBoundary -and
                        (Get-Date) -ge $nextNativeDialogCheck) {
                    # An action menu can remain visible behind a still-active
                    # campaign-choice modal. Resolve a newly published choice
                    # before treating any visible action control as terminal.
                    $script:storyTrace = [string] (Get-RuntimeTraceText)
                    $modalQueryCount = ([regex]::Matches(
                        $script:storyTrace,
                        'dialog-action-query rows=')).Count
                    $modalChoice = Get-LatestDialogActionQuery `
                        -TraceText $script:storyTrace
                    if ($modalQueryCount -gt
                            $script:consumedDialogQueryCount -and
                            $ExerciseStoryChoice -and
                            $null -ne $modalChoice -and
                            $modalChoice.Rows -ge 1) {
                        Write-Output (('story choice appeared before native ' +
                            'action terminal: panel_x={0} row0={1}') -f
                            $modalChoice.PanelX, $modalChoice.Row0)
                        Invoke-DialogFirstChoice -Query $modalChoice
                        ++$storyChoiceCount
                        Write-Output ('story choice count: {0}' -f
                            $storyChoiceCount)
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        continue
                    }
                    $nativeWindows = Get-GameWindows
                    if ($transitionInProgress -and $nativeWindows -match
                            'id=1287 class=Button .* visible=True') {
                        # The third transition page reaches an original resource
                        # 0x117 action-menu demonstration. It is modal by design;
                        # closing it through the native Cancel button resumes the
                        # same handler. Sending story clicks to the game window
                        # cannot reach this child dialog and only appears hung.
                        Write-Output (('transition action menu appeared: ' +
                            'closing with native cancel at click={0}') -f
                            $storyClick)
                        $cancelLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1287 `
                            -Post `
                            -Activate)
                        if (-not ($cancelLines | Where-Object { "$_" -eq 'sent' })) {
                            throw ('transition action menu cancel failed: ' +
                                ($cancelLines -join '; '))
                        }
                        $clickDeadline = (Get-Date).AddSeconds(
                            $clickTimeoutSeconds)
                        $lastClickAt = Get-Date
                        $nextNativeDialogCheck = (Get-Date).AddSeconds(1)
                        continue
                    }
                    if ($lastTransitionResultAt -gt $lastTransitionCommandAt -and
                            $nativeWindows -match
                            'id=1287 class=Button .* visible=True') {
                        $storyTerminalReached = $true
                        Write-Output (('story terminated at native unit action menu: ' +
                            'click={0}') -f $storyClick)
                        break
                    }
                    $nextNativeDialogCheck = (Get-Date).AddSeconds(2)
                }
                if (-not $readyForClick -and -not $storyBoundary -and
                        -not $transitionBoundary -and
                        $afterBegin -gt $afterComplete -and
                        (Get-Date) -ge $nextClickRetry -and
                        ($afterBegin -gt $lastClickedWaitBegin -or
                            ((Get-Date) - $lastClickAt).TotalSeconds -ge 4)) {
                    Write-Output ('story click retry: click={0}' -f $storyClick)
                    Invoke-StoryMouseClick
                    $lastClickedWaitBegin = $afterBegin
                    $lastClickAt = Get-Date
                    $nextClickRetry = (Get-Date).AddMilliseconds(750)
                }
            } while (-not $readyForClick -and -not $storyBoundary -and
                -not $transitionBoundary -and
                (Get-Date) -lt $clickDeadline)
            if ($transitionBoundary) {
                Write-Output (('story boundary reached by completed campaign transition: ' +
                    'clicks={0} complete={1}') -f $storyClick, $afterComplete)
                $storyTerminalReached = $true
                break
            }
            if ($storyTerminalReached) {
                break
            }
            if ($storyBoundary) {
                Write-Output ('story boundary reached: clicks={0} complete={1}' -f
                    $storyClick, $afterComplete)
                if (-not $ExerciseStoryChoice) {
                    Get-GameWindows
                }
                if ($ExerciseStoryChoice) {
                    $choiceReadyDeadline = (Get-Date).AddSeconds(10)
                    $choiceQuery = $null
                    do {
                        $script:storyTrace = Get-RuntimeTraceText
                        $choiceQuery = Get-LatestDialogActionQuery `
                            -TraceText $script:storyTrace
                        $choiceQueryCount = ([regex]::Matches(
                            $script:storyTrace,
                            'dialog-action-query rows=')).Count
                        if ($choiceQueryCount -gt
                                $script:consumedDialogQueryCount -and
                                $null -ne $choiceQuery -and
                                $choiceQuery.Rows -ge 1) {
                            break
                        }
                        Start-Sleep -Milliseconds 50
                    } while ((Get-Date) -lt $choiceReadyDeadline)
                    if ($null -eq $choiceQuery -or $choiceQuery.Rows -lt 1) {
                        throw 'first story choice did not finish drawing'
                    }
                    Start-Sleep -Milliseconds 100
                    Invoke-DialogFirstChoice -Query $choiceQuery
                    ++$storyChoiceCount
                    Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                    continue
                }
                $storyTerminalReached = $true
                break
            }
            if (-not $readyForClick) {
                if ($ExerciseStoryChoice) {
                    $choiceQuery = Get-LatestDialogActionQuery `
                        -TraceText $storyTrace
                    $afterDialogQueries = ([regex]::Matches(
                        $storyTrace, 'dialog-action-query rows=')).Count
                    if ($afterDialogQueries -gt
                            $script:consumedDialogQueryCount -and
                            $null -ne $choiceQuery -and $choiceQuery.Rows -ge 1) {
                        Write-Output (('story choice appeared after click {0}: ' +
                            'panel_x={1} row0={2}') -f $storyClick,
                            $choiceQuery.PanelX, $choiceQuery.Row0)
                        Invoke-DialogFirstChoice -Query $choiceQuery
                        ++$storyChoiceCount
                        continue
                    }
                }
                if ($env:CAOCAO_GATE_FAILURE_PAUSE_SECONDS) {
                    $failurePauseSeconds =
                        [int] $env:CAOCAO_GATE_FAILURE_PAUSE_SECONDS
                    Write-Output (('story failure pause: click={0} pid={1} ' +
                        'desktop={2} seconds={3}') -f $storyClick,
                        $gameProcessId, $desktopName, $failurePauseSeconds)
                    Start-Sleep -Seconds $failurePauseSeconds
                }
                throw ('story did not advance after click ' + $storyClick)
            }
            Write-Output ('story interaction advanced: click={0} begin={1} complete={2}' -f
                $storyClick, $afterBegin, $afterComplete)
        }

        if (-not $storyTerminalReached) {
            throw ('story did not reach a terminal boundary within ' +
                $StoryClicks + ' interactions')
        }
        if ($storyTrace -notmatch 'sequence-command code=14 ') {
            throw 'story trace does not contain the native action-text command'
        }
        if ($storyTrace -match 'native-exception ') {
            throw 'story trace contains a native exception'
        }

        if ($env:CAOCAO_GATE_VERIFY_POST_STORY) {
            $postStoryWindows = ''
            $postStoryWindowDeadline = (Get-Date).AddSeconds(30)
            $postStoryStableSamples = 0
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited before the post-story window stabilized'
                }
                $postStoryWindows = Get-GameWindows
                # Match the unit-detail controls instead of its localized
                # title so this Windows PowerShell 5 script stays encoding
                # independent.
                if ($postStoryWindows -match
                        'id=1027 class=Button .* visible=True' -and
                        $postStoryWindows -match
                        'id=1028 class=Button .* visible=True') {
                    # The transition's final unit roster is interactive. A
                    # story click can legitimately select a unit and open its
                    # native detail page. Confirm it through the actual button
                    # before requiring the first battle action menu.
                    Write-Output 'post-story unit detail appeared: confirming'
                    $confirmLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 2 `
                        -WindowMatchControlId 1027 `
                        -Post `
                        -Activate)
                    if (-not ($confirmLines | Where-Object { "$_" -eq 'sent' })) {
                        throw ('post-story unit detail confirmation failed: ' +
                            ($confirmLines -join '; '))
                    }
                    $postStoryStableSamples = 0
                    Start-Sleep -Milliseconds 250
                    continue
                }
                $nativeActionMenuVisible = $postStoryWindows -match
                    'id=1287 class=Button .* visible=True'
                $nativeModalVisible = $postStoryWindows -match
                    'window=\d+ class=#32770 .* visible=True'
                if ($nativeActionMenuVisible -or -not $nativeModalVisible) {
                    if ($postStoryWindows -match
                        'id=113 class=ToolbarWindow32 .* visible=True') {
                        ++$postStoryStableSamples
                        if ($postStoryStableSamples -ge 8) { break }
                    } else {
                        $postStoryStableSamples = 0
                    }
                } else {
                    $postStoryStableSamples = 0
                }
                Start-Sleep -Milliseconds 250
            } while ((Get-Date) -lt $postStoryWindowDeadline)
            if ($postStoryStableSamples -lt 8) {
                $visibleModalSummary = [string]::Join('; ', @(
                    [regex]::Matches(
                        $postStoryWindows,
                        'window=\d+ class=(?<class>[^ ]+) title=(?<title>[^\r\n]*) visible=True') |
                        ForEach-Object {
                            '{0}:{1}' -f $_.Groups['class'].Value,
                            $_.Groups['title'].Value
                        }))
                throw (('main game window did not remain stable after the ' +
                    'story boundary; visible top-level windows: {0}') -f
                    $visibleModalSummary)
            }
            $visibleClasses = [regex]::Matches(
                $postStoryWindows,
                'window=\d+ class=(?<class>[^ ]+) title=[^\r\n]* visible=True') |
                ForEach-Object { $_.Groups['class'].Value } |
                Where-Object { $_ -in @(
                    'ToolbarWindow32', 'HexMapName', 'HexTurnName') } |
                Sort-Object -Unique
            Write-Output ('post-story visible native classes: {0}' -f
                ($visibleClasses -join ', '))
        }

        if ($ExerciseUnitAction) {
            $unitActionWindows = Get-GameWindows
            if ($unitActionWindows -notmatch
                    'id=1291 class=Button .* visible=True') {
                # A battle round begins in unit-selection mode. Open the menu
                # by clicking an actual friendly sprite rendered by the native
                # map routine; an action menu on entry would bypass this path.
                $initialSelectionTrace = [string] (Get-RuntimeTraceText)
                $initialRenderMatches = [regex]::Matches(
                    $initialSelectionTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                $initialPositions = @{}
                foreach ($renderMatch in $initialRenderMatches) {
                    $initialPositions[
                        [int] $renderMatch.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $renderMatch.Groups['x'].Value
                            Y = [int] $renderMatch.Groups['y'].Value
                        }
                }
                $initialActionUnit = -1
                foreach ($friendlyUnit in @(0, 15, 16, 17, 21, 22)) {
                    if (-not $initialPositions.ContainsKey($friendlyUnit)) {
                        continue
                    }
                    $friendlyPosition = $initialPositions[$friendlyUnit]
                    Invoke-StoryMouseClick `
                        -X $friendlyPosition.X -Y $friendlyPosition.Y
                    $initialMenuDeadline = (Get-Date).AddSeconds(12)
                    do {
                        Start-Sleep -Milliseconds 100
                        $unitActionWindows = Get-GameWindows
                        if ($unitActionWindows -match
                                'id=1291 class=Button .* visible=True') {
                            $initialActionUnit = $friendlyUnit
                            break
                        }
                    } while ((Get-Date) -lt $initialMenuDeadline)
                    if ($initialActionUnit -ne -1) { break }
                }
                if ($initialActionUnit -eq -1) {
                    throw 'initial friendly unit did not open the native action menu'
                }
                Write-Output (('initial unit action checkpoint: menu opened for ' +
                    'unit={0}') -f $initialActionUnit)
            }
            if ($env:CAOCAO_GATE_DUMP_ACTION_MENU) {
                Write-Output '--- INITIAL UNIT ACTION WINDOWS ---'
                Write-Output $unitActionWindows
            }

            # The menu is a child dialog owned by the main window. Click the
            # actual native wait button so the check covers message routing and
            # command execution rather than sending a synthetic WM_COMMAND.
            $unitActionPosition = ((10 -band 0xffff) -shl 16) -bor
                (40 -band 0xffff)
            $unitActionTraceBefore = Get-RuntimeTraceText
            $unitActionHoverBefore = ([regex]::Matches(
                $unitActionTraceBefore, 'hover-wait phase=begin')).Count
            $unitActionRenderBefore = ([regex]::Matches(
                $unitActionTraceBefore, 'render-map-unit ')).Count
            $unitActionSequenceBefore = ([regex]::Matches(
                $unitActionTraceBefore, 'sequence-command code=')).Count
            $unitCandidateCountBefore = ([regex]::Matches(
                $unitActionTraceBefore,
                'battle-active-candidate-count value=')).Count
            $unitRoundTransitionBefore = ([regex]::Matches(
                $unitActionTraceBefore,
                'battle-round-transition begin')).Count
            $unitRoundTransitionEndBefore = ([regex]::Matches(
                $unitActionTraceBefore,
                'battle-round-transition end result=')).Count
            $unitActionEndBefore = ([regex]::Matches(
                $unitActionTraceBefore,
                'battle-unit-action end unit=(?<unit>\d+) ' +
                'result=(?<result>\d+)')).Count
            $unitActionLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 1291 `
                -WindowMatchControlId 1287 `
                -LParam $unitActionPosition `
                -LeftClick `
                -Post `
                -Activate)
            if (-not ($unitActionLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('unit wait action failed: ' +
                    ($unitActionLines -join '; '))
            }

            $unitActionDeadline = (Get-Date).AddSeconds(30)
            $unitActionMenuDismissed = $false
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw 'game exited while applying the native wait action'
                }
                Start-Sleep -Milliseconds 100
                $unitActionWindows = Get-GameWindows
                if ($unitActionWindows -notmatch
                        'id=1287 class=Button .* visible=True') {
                    $unitActionMenuDismissed = $true
                    break
                }
            } while ((Get-Date) -lt $unitActionDeadline)
            if (-not $unitActionMenuDismissed) {
                throw 'native wait action did not dismiss the unit action menu'
            }

            $unitResumeDeadline = (Get-Date).AddSeconds(15)
            $unitActionResumed = $false
            do {
                $unitActionTraceAfter = Get-RuntimeTraceText
                $unitActionHoverAfter = ([regex]::Matches(
                    $unitActionTraceAfter, 'hover-wait phase=begin')).Count
                $unitActionRenderAfter = ([regex]::Matches(
                    $unitActionTraceAfter, 'render-map-unit ')).Count
                $unitActionSequenceAfter = ([regex]::Matches(
                    $unitActionTraceAfter, 'sequence-command code=')).Count
                $unitActionResumed =
                    $unitActionHoverAfter -gt $unitActionHoverBefore -or
                    $unitActionRenderAfter -gt $unitActionRenderBefore -or
                    $unitActionSequenceAfter -gt $unitActionSequenceBefore
                if ($unitActionResumed) { break }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $unitResumeDeadline)
            if (-not $unitActionResumed) {
                throw 'native wait action did not resume the battle input loop'
            }
            if ($unitActionTraceAfter -match 'native-exception ') {
                throw 'unit action trace contains a native exception'
            }
            $unitActionWindows = Get-GameWindows
            if ($unitActionWindows -notmatch
                    'id=113 class=ToolbarWindow32 .* visible=True') {
                throw 'unit action did not return to the battle toolbar state'
            }
            Write-Output 'unit action checkpoint: native wait command accepted'

            # The final story click can open a unit menu before the recovered
            # battle loop receives control. Dismissing that menu is not a unit
            # action. Re-select a friendly map unit after the loop is active
            # and require the recovered action function to return one.
            $freshActionSucceeded = $false
            $freshActionTrace = Get-RuntimeTraceText
            $freshActionEndMatches = @([regex]::Matches(
                $freshActionTrace,
                'battle-unit-action end unit=(?<unit>\d+) ' +
                'result=(?<result>\d+)'))
            if ($freshActionEndMatches.Count -gt $unitActionEndBefore) {
                $freshResult = [int] $freshActionEndMatches[
                    $freshActionEndMatches.Count - 1].Groups['result'].Value
                $freshActionSucceeded = $freshResult -eq 1
            } else {
                $freshPositions = @{}
                $freshRenderMatches = [regex]::Matches(
                    $freshActionTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                foreach ($match in $freshRenderMatches) {
                    $freshPositions[[int] $match.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $match.Groups['x'].Value
                            Y = [int] $match.Groups['y'].Value
                        }
                }

                foreach ($freshUnit in @(0, 15, 16, 17, 21, 22)) {
                    if (-not $freshPositions.ContainsKey($freshUnit)) {
                        continue
                    }
                    $freshActionBeginBefore = ([regex]::Matches(
                        (Get-RuntimeTraceText),
                        'battle-unit-action begin unit=')).Count
                    $freshPosition = $freshPositions[$freshUnit]
                    Invoke-StoryMouseClick `
                        -X $freshPosition.X -Y $freshPosition.Y

                    $freshMenuDeadline = (Get-Date).AddSeconds(12)
                    $freshMenuVisible = $false
                    $freshBeginObserved = $false
                    do {
                        Start-Sleep -Milliseconds 100
                        $freshActionTrace = Get-RuntimeTraceText
                        $freshBeginCount = ([regex]::Matches(
                            $freshActionTrace,
                            'battle-unit-action begin unit=')).Count
                        $freshBeginObserved = $freshBeginCount -gt
                            $freshActionBeginBefore
                        $freshWindows = Get-GameWindows
                        $freshMenuVisible = $freshWindows -match
                            'id=1287 class=Button .* visible=True'
                        if ($freshMenuVisible -or $freshBeginObserved) {
                            break
                        }
                    } while ((Get-Date) -lt $freshMenuDeadline)
                    if (-not $freshBeginObserved -and -not $freshMenuVisible) {
                        continue
                    }

                    if ($freshMenuVisible) {
                        $freshWaitLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 1291 `
                            -WindowMatchControlId 1287 `
                            -LParam $unitActionPosition `
                            -LeftClick `
                            -Post `
                            -Activate)
                        if (-not ($freshWaitLines |
                                Where-Object { "$_" -eq 'sent' })) {
                            throw ('fresh unit wait action failed: ' +
                                ($freshWaitLines -join '; '))
                        }
                    }

                    $freshActionResultDeadline = (Get-Date).AddSeconds(15)
                    do {
                        Start-Sleep -Milliseconds 100
                        $freshActionTrace = Get-RuntimeTraceText
                        $freshActionEndMatches = @([regex]::Matches(
                            $freshActionTrace,
                            'battle-unit-action end unit=(?<unit>\d+) ' +
                            'result=(?<result>\d+)'))
                        if ($freshActionEndMatches.Count -gt
                                $unitActionEndBefore) {
                            $freshResult = [int] $freshActionEndMatches[
                                $freshActionEndMatches.Count - 1].
                                Groups['result'].Value
                            $freshActionSucceeded = $freshResult -eq 1
                            break
                        }
                    } while ((Get-Date) -lt $freshActionResultDeadline)
                    if ($freshActionSucceeded -or
                            $freshActionEndMatches.Count -gt
                                $unitActionEndBefore) {
                        Write-Output (('fresh unit action checkpoint: ' +
                            'unit={0} result={1}') -f
                            $freshUnit, $freshResult)
                        break
                    }
                }
            }
            if (-not $freshActionSucceeded) {
                $freshActionTrace = Get-RuntimeTraceText
                if ($freshActionTrace -match 'battle-unit-action end unit=\d+ result=0') {
                    throw 'fresh friendly unit action returned zero'
                }
                throw 'fresh friendly unit action did not enter the recovered routine'
            }

            # The recovered round loop must still expose another unspent
            # friendly unit after the first action. Select it through the real
            # map control and require a fresh native action menu to appear.
            $candidateDeadline = (Get-Date).AddSeconds(20)
            $candidateTrace = ''
            $candidateMatches = @()
            $candidateCountMatches = @()
            do {
                $candidateTrace = Get-RuntimeTraceText
                $candidateMatches = @([regex]::Matches(
                    $candidateTrace,
                    '(?m)^battle-active-candidate unit=(?<unit>\d+) ' +
                    'x=(?<x>\d+) y=(?<y>\d+)\r?$'))
                $candidateCountMatches = @([regex]::Matches(
                    $candidateTrace,
                    'battle-active-candidate-count value=(?<count>\d+)'))
                if ($candidateCountMatches.Count -gt
                        $unitCandidateCountBefore) {
                    break
                }
                Start-Sleep -Milliseconds 100
            } while ((Get-Date) -lt $candidateDeadline)
            if ($candidateCountMatches.Count -le $unitCandidateCountBefore) {
                throw 'battle did not resume the next unit selection phase'
            }
            $activeCandidateCount = [int] $candidateCountMatches[
                $candidateCountMatches.Count - 1].Groups['count'].Value

            if ($activeCandidateCount -eq 0) {
                $roundDeadline = (Get-Date).AddSeconds(40)
                $roundCompleted = $false
                $roundClicks = 0
                $nextRoundClick = Get-Date
                $roundSidePhaseOneBefore = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    '(?m)^battle-side-round phase=1\r?$')).Count
                $roundSideEndBefore = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    '(?m)^battle-side-round end state=\d+\r?$')).Count
                $roundNextActiveBefore = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    '(?m)^battle-active-round enter\r?$')).Count
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited during the battle round transition'
                    }
                    $roundTrace = Get-RuntimeTraceText
                    $roundBeginCount = ([regex]::Matches(
                        $roundTrace,
                        'battle-round-transition begin')).Count
                    $roundEndCount = ([regex]::Matches(
                        $roundTrace,
                        'battle-round-transition end result=')).Count
                    if ($roundEndCount -gt $unitRoundTransitionEndBefore) {
                        $roundCompleted = $true
                        break
                    }
                    if ($roundBeginCount -gt $unitRoundTransitionBefore -and
                            (Get-Date) -ge $nextRoundClick -and
                            $roundClicks -lt 20) {
                        Invoke-StoryMouseClick
                        ++$roundClicks
                        $nextRoundClick = (Get-Date).AddSeconds(1)
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $roundDeadline)
                if (-not $roundCompleted) {
                    throw 'battle round transition did not complete'
                }
                Write-Output (('battle round checkpoint: transition completed ' +
                    'after friendly candidates reached zero; clicks={0}') -f
                    $roundClicks)

                $roundSidePhaseOneDeadline = (Get-Date).AddSeconds(45)
                $roundSidePhaseOneCount = $roundSidePhaseOneBefore
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited before the enemy battle phase started'
                    }
                    $roundSideTrace = Get-RuntimeTraceText
                    $roundSidePhaseOneCount = ([regex]::Matches(
                        $roundSideTrace,
                        '(?m)^battle-side-round phase=1\r?$')).Count
                    if ($roundSidePhaseOneCount -gt
                            $roundSidePhaseOneBefore) {
                        break
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $roundSidePhaseOneDeadline)
                if ($roundSidePhaseOneCount -le $roundSidePhaseOneBefore) {
                    throw 'battle did not enter the enemy side phase after the round transition'
                }
                Write-Output 'battle enemy phase checkpoint: native phase 1 started'

                $nextFriendlyRoundDeadline = (Get-Date).AddSeconds(45)
                $roundSideEndCount = $roundSideEndBefore
                $roundNextActiveCount = $roundNextActiveBefore
                do {
                    if (-not (Get-Process -Id $gameProcessId `
                            -ErrorAction SilentlyContinue)) {
                        throw 'game exited before the next friendly battle round started'
                    }
                    $nextFriendlyRoundTrace = Get-RuntimeTraceText
                    $roundSideEndCount = ([regex]::Matches(
                        $nextFriendlyRoundTrace,
                        '(?m)^battle-side-round end state=\d+\r?$')).Count
                    $roundNextActiveCount = ([regex]::Matches(
                        $nextFriendlyRoundTrace,
                        '(?m)^battle-active-round enter\r?$')).Count
                    if ($roundSideEndCount -gt $roundSideEndBefore -and
                            $roundNextActiveCount -gt $roundNextActiveBefore) {
                        break
                    }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $nextFriendlyRoundDeadline)
                if ($roundSideEndCount -le $roundSideEndBefore) {
                    throw 'enemy side phase did not complete'
                }
                if ($roundNextActiveCount -le $roundNextActiveBefore) {
                    throw 'the next friendly battle round did not start'
                }
                Write-Output 'battle round cycle checkpoint: next friendly round started'

                if ($ExerciseMovement) {
                    # A friendly unit starts selected only after the battle loop
                    # is active again. Click the sprite, then a visible adjacent
                    # map cell. The original target-selection loop must move the
                    # unit and only then open the action menu at its destination.
                    $movementTraceBefore = Get-RuntimeTraceText
                    $movementPositions = @{}
                    $movementRenderMatches = [regex]::Matches(
                        $movementTraceBefore,
                        '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                        'unit=(?<unit>\d+)\r?$')
                    foreach ($movementMatch in $movementRenderMatches) {
                        $movementPositions[
                            [int] $movementMatch.Groups['unit'].Value] =
                            [pscustomobject] @{
                                X = [int] $movementMatch.Groups['x'].Value
                                Y = [int] $movementMatch.Groups['y'].Value
                            }
                    }
                    $movementUnit = -1
                    foreach ($friendlyUnit in @(16, 17, 0, 15, 21, 22)) {
                        if ($movementPositions.ContainsKey($friendlyUnit)) {
                            $movementUnit = $friendlyUnit
                            break
                        }
                    }
                    if ($movementUnit -eq -1) {
                        throw 'no friendly unit was available for movement'
                    }

                    $movementStart = $movementPositions[$movementUnit]
                    $movementDestinations = @(
                        [pscustomobject] @{
                            X = $movementStart.X
                            Y = $movementStart.Y - 0x30
                        },
                        [pscustomobject] @{
                            X = $movementStart.X + 0x30
                            Y = $movementStart.Y
                        },
                        [pscustomobject] @{
                            X = $movementStart.X
                            Y = $movementStart.Y + 0x30
                        },
                        [pscustomobject] @{
                            X = $movementStart.X - 0x30
                            Y = $movementStart.Y
                        })
                    $movementTargetBefore = ([regex]::Matches(
                        $movementTraceBefore,
                        'selected-unit-action target-select result=1')).Count

                    Invoke-StoryMouseClick `
                        -X $movementStart.X -Y $movementStart.Y
                    Start-Sleep -Milliseconds 750

                    $movementDestination = $null
                    foreach ($candidateDestination in $movementDestinations) {
                        if ($candidateDestination.X -lt 0 -or
                                $candidateDestination.Y -lt 0) {
                            continue
                        }
                        Invoke-StoryMouseClick `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y
                        $movementDeadline = (Get-Date).AddSeconds(8)
                        do {
                            if (-not (Get-Process -Id $gameProcessId `
                                    -ErrorAction SilentlyContinue)) {
                                throw 'game exited while moving a friendly unit'
                            }
                            Start-Sleep -Milliseconds 100
                            $movementWindows = Get-GameWindows
                            if ($movementWindows -match
                                    'id=1291 class=Button .* visible=True') {
                                $movementDestination = $candidateDestination
                                break
                            }
                        } while ((Get-Date) -lt $movementDeadline)
                        if ($null -ne $movementDestination) { break }
                    }
                    if ($null -eq $movementDestination) {
                        throw 'friendly unit did not move and open its action menu'
                    }

                    $movementTraceAfter = Get-RuntimeTraceText
                    $movementTargetAfter = ([regex]::Matches(
                        $movementTraceAfter,
                        'selected-unit-action target-select result=1')).Count
                    if ($movementTargetAfter -le $movementTargetBefore) {
                        throw 'friendly movement did not complete native target selection'
                    }
                    $destinationRendered = [regex]::IsMatch(
                        $movementTraceAfter,
                        ('(?m)^render-map-unit x={0} y={1} unit={2}\r?$' -f
                            $movementDestination.X,
                            $movementDestination.Y,
                            $movementUnit))
                    if (-not $destinationRendered) {
                        throw ('friendly unit {0} was not rendered at movement destination {1},{2}' -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y)
                    }
                    Write-Output (('movement checkpoint: unit={0} {1},{2}->{3},{4} action menu opened after arrival') -f
                        $movementUnit, $movementStart.X, $movementStart.Y,
                        $movementDestination.X, $movementDestination.Y)

                    $movementActionPosition = ((10 -band 0xffff) -shl 16) -bor
                        (40 -band 0xffff)
                    $movementWaitLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 1291 `
                        -WindowMatchControlId 1287 `
                        -LParam $movementActionPosition `
                        -LeftClick `
                        -Post `
                        -Activate)
                    if (-not ($movementWaitLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('movement wait action failed: ' +
                            ($movementWaitLines -join '; '))
                    }
                    $movementMenuDeadline = (Get-Date).AddSeconds(15)
                    do {
                        Start-Sleep -Milliseconds 100
                        $movementWindows = Get-GameWindows
                        if ($movementWindows -notmatch
                                'id=1287 class=Button .* visible=True') {
                            break
                        }
                    } while ((Get-Date) -lt $movementMenuDeadline)
                    if ($movementWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'movement destination action menu did not close'
                    }
                    Write-Output 'movement checkpoint: destination wait accepted'
                }
            } else {
                $renderedPositions = @{}
                $renderMatches = [regex]::Matches(
                    $candidateTrace,
                    '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                    'unit=(?<unit>\d+)\r?$')
                foreach ($match in $renderMatches) {
                    $renderedPositions[[int] $match.Groups['unit'].Value] =
                        [pscustomobject] @{
                            X = [int] $match.Groups['x'].Value
                            Y = [int] $match.Groups['y'].Value
                        }
                }

                $secondActionUnit = -1
                $secondActionMenuOpened = $false
                $candidateUnits = @($candidateMatches |
                    ForEach-Object { [int] $_.Groups['unit'].Value } |
                    Sort-Object -Unique)
                foreach ($candidateUnit in $candidateUnits) {
                    if (-not $renderedPositions.ContainsKey($candidateUnit)) {
                        continue
                    }
                    $candidatePosition = $renderedPositions[$candidateUnit]
                    Invoke-StoryMouseClick `
                        -X $candidatePosition.X -Y $candidatePosition.Y
                    $secondActionDeadline = (Get-Date).AddSeconds(5)
                    do {
                        Start-Sleep -Milliseconds 100
                        $secondActionWindows = Get-GameWindows
                        if ($secondActionWindows -match
                                'id=1291 class=Button .* visible=True') {
                            $secondActionUnit = $candidateUnit
                            $secondActionMenuOpened = $true
                            break
                        }
                    } while ((Get-Date) -lt $secondActionDeadline)
                    if ($secondActionMenuOpened) { break }
                }
                if (-not $secondActionMenuOpened) {
                    throw 'second active friendly unit did not open an action menu'
                }
                Write-Output (('second unit action checkpoint: menu reopened for ' +
                    'unit={0} from active candidates={1}') -f
                    $secondActionUnit, ($candidateUnits -join ','))
            }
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
    # Read the startup proof independently from the large trace snapshot. The
    # game has already been exercised for several minutes at this point, and a
    # second seek to the beginning avoids treating an active-file read race as
    # discarded native-section protection.
    $protectionProof = Select-String `
        -LiteralPath $tracePath `
        -SimpleMatch 'readable code-only mode: protected' `
        -Quiet
    if (-not $protectionProof) {
        throw 'runtime trace does not prove native executable protection'
    }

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
        throw "final audio mute verification failed: $audioResult"
    }

    $runtimePath = if ($ExerciseMovement) {
        'completed the first-stage story, unit wait, enemy round and friendly movement'
    } elseif ($ExerciseUnitAction) {
        'completed the first-stage story boundary and native wait action'
    } elseif ($ExerciseStory) {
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
