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
    [switch] $ExerciseAttack,
    [switch] $ExerciseMovement,
    [switch] $ExerciseMovementCancel,
    [switch] $ExerciseEnvironmentDialog,
    [switch] $ExerciseLoadProgressDialog,
    [switch] $ExerciseLoadGame,
    [ValidateRange(0, 9)]
    [int] $LoadSlotIndex = 0,
    [switch] $ExerciseSaveGame,
    [switch] $ExerciseInformationMenus,
    [switch] $ExerciseApplicationMenuExtensions,
    [ValidateRange(1, 240)]
    [int] $StoryClicks = 240,
    [string] $EvidenceOutput
)

$ErrorActionPreference = 'Stop'
$root = Split-Path -Parent $PSScriptRoot
$executablePath = (Resolve-Path -LiteralPath $Executable).Path
$imagePath = (Resolve-Path -LiteralPath $Image).Path
$sourceNativeDirectoryPath = (Resolve-Path -LiteralPath $NativeDirectory).Path
$nativeDirectoryPath = $sourceNativeDirectoryPath
$workingDirectoryPath = $root
$sandboxRoot = $null
$backgroundLauncher = Join-Path $PSScriptRoot 'run-desktop-background.ps1'
$windowAudit = Join-Path $PSScriptRoot 'audit-hidden-windows.ps1'
$controlInvoker = Join-Path $PSScriptRoot 'invoke-hidden-desktop-control.ps1'
$audioMuter = Join-Path $PSScriptRoot 'mute-process-audio.ps1'

if ($ExerciseStoryChoice -and -not $ExerciseStory) {
    throw 'ExerciseStoryChoice requires ExerciseStory'
}
if ($ExerciseUnitAction -and -not $ExerciseStory) {
    throw 'ExerciseUnitAction requires ExerciseStory'
}
if ($ExerciseMovement -and -not $ExerciseUnitAction) {
    throw 'ExerciseMovement requires ExerciseUnitAction'
}
if ($ExerciseMovementCancel -and -not $ExerciseMovement) {
    throw 'ExerciseMovementCancel requires ExerciseMovement'
}
if ($ExerciseAttack -and -not $ExerciseUnitAction) {
    throw 'ExerciseAttack requires ExerciseUnitAction'
}
if ($ExerciseAttack -and $ExerciseMovement) {
    throw 'ExerciseAttack and ExerciseMovement are separate acceptance gates'
}
if ($ExerciseSaveGame -and -not $ExerciseLoadGame) {
    throw 'ExerciseSaveGame requires ExerciseLoadGame'
}
if ($ExerciseInformationMenus -and -not $ExerciseLoadGame) {
    throw 'ExerciseInformationMenus requires ExerciseLoadGame'
}
if ($ExerciseApplicationMenuExtensions -and (
        $ExerciseStory -or $ExerciseUnitAction -or $ExerciseAttack -or
        $ExerciseMovement -or $ExerciseEnvironmentDialog -or
        $ExerciseLoadProgressDialog -or $ExerciseLoadGame)) {
    throw 'ExerciseApplicationMenuExtensions is a separate title-menu acceptance gate'
}
if ($ExerciseSaveGame) {
    $sandboxCreator = Join-Path $PSScriptRoot 'new-runtime-sandbox.ps1'
    $sandboxBase = Join-Path $root 'build-win32\runtime-sandboxes'
    [void] (New-Item -ItemType Directory -Path $sandboxBase -Force)
    $sandboxRoot = Join-Path $sandboxBase ([guid]::NewGuid().ToString('N'))
    $sandbox = & $sandboxCreator `
        -SourceDirectory $sourceNativeDirectoryPath `
        -DestinationRoot $sandboxRoot
    $nativeDirectoryPath = $sandbox.NativeDirectory
    $workingDirectoryPath = $sandbox.WorkingDirectory
}
$musicHelperPath = Join-Path $nativeDirectoryPath 'Mp3SERV.DAT'
if ($ExerciseLoadGame -and (
        $ExerciseStory -or $ExerciseUnitAction -or $ExerciseAttack -or
        $ExerciseMovement -or $ExerciseEnvironmentDialog -or
        $ExerciseLoadProgressDialog)) {
    throw 'ExerciseLoadGame is a separate title-menu acceptance gate'
}

$gameProcessId = 0
$gameProcess = $null
$audioWatcherProcessId = 0
$desktopName = $null
$environmentDialogExercised = $false
$environmentStateApplied = $false
$environmentStateRestored = $false
$loadProgressDialogExercised = $false
$loadGameExercised = $false
$saveGameExercised = $false
$informationMenusExercised = 0
$informationMenuEvidence = $null
$applicationMenuExtensionsExercised = $false
$applicationMenuExtensionEvidence = $null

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
    Write-Host '--- WINDOWS ON WAIT TIMEOUT ---'
    Get-GameWindows | Out-Host
    Get-GameWindows | Set-Content -LiteralPath `
        (Join-Path $root 'build-win32\wait-timeout-audit.log') -Encoding UTF8
    throw "timed out waiting for $Description"
}

function Invoke-NativeCommandDialog {
    param(
        [Parameter(Mandatory = $true)]
        [uint32] $Command,
        [Parameter(Mandatory = $true)]
        [string] $DialogTitle,
        [Parameter(Mandatory = $true)]
        [int] $CloseControlId,
        [string] $RequiredPattern = '',
        [Parameter(Mandatory = $true)]
        [string] $Description
    )
    $commandLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId 0 `
        -WindowMatchControlId 113 `
        -Message 0x0111 `
        -WParam $Command `
        -Post)
    if (-not ($commandLines | Where-Object { $_ -eq 'sent' })) {
        throw ($Description + ' command failed: ' + ($commandLines -join '; '))
    }
    $titlePattern = 'class=#32770 title=' +
        [regex]::Escape($DialogTitle) + ' .*visible=True'
    $dialogWindows = Wait-ForGameState {
        param($windows)
        ($windows -match $titlePattern) -and
            ([string]::IsNullOrEmpty($RequiredPattern) -or
             ($windows -match $RequiredPattern))
    } $Description
    $closeLines = @(& $controlInvoker `
        -ProcessId $gameProcessId `
        -DesktopName $desktopName `
        -ControlId $CloseControlId `
        -Message 0x00F5)
    if (-not ($closeLines | Where-Object { $_ -match '^\d+$' })) {
        throw ($Description + ' did not close: ' + ($closeLines -join '; '))
    }
    [void] (Wait-ForGameState {
        param($windows)
        ($windows -notmatch $titlePattern) -and
            ($windows -match 'id=113 class=ToolbarWindow32 .* visible=True')
    } ('the stage after closing ' + $Description))
    Write-Output ('runtime checkpoint: ' + $Description +
        ' opened and the stage restored')
    return $dialogWindows
}

try {
    $launchLines = & $backgroundLauncher `
        -Executable $executablePath `
        -WorkingDirectory $workingDirectoryPath `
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

    function Get-AudioRequestEvidence {
        param([string] $TraceText)
        $events = @()
        foreach ($line in ($TraceText -split "`r?`n")) {
            if ($line -match ('^audio-request kind=(\S+) action=(\S+) ' +
                    'target=(.*?) value=(-?\d+) detail=(\d+) ' +
                    'flags=0x([0-9a-f]+) muted=(\d+)$')) {
                $events += [pscustomobject] @{
                    kind = $Matches[1]
                    action = $Matches[2]
                    target = $Matches[3]
                    value = [int] $Matches[4]
                    detail = [long] $Matches[5]
                    flags = $Matches[6]
                    muted = [int] $Matches[7]
                }
            }
        }
        $sound = @($events | Where-Object { $_.kind -eq 'sound' })
        $cdAudio = @($events | Where-Object { $_.kind -eq 'cd-audio' })
        $mci = @($events | Where-Object { $_.kind -eq 'mci' })
        $avi = @($events | Where-Object { $_.kind -eq 'avi' })
        $helper = @($events | Where-Object { $_.kind -eq 'music-helper' })
        return [ordered] @{
            eventCount = $events.Count
            soundRequestCount = $sound.Count
            soundTargets = @($sound | Where-Object { $_.action -eq 'play' } |
                Select-Object -ExpandProperty target -Unique | Sort-Object)
            cdAudioRequestCount = $cdAudio.Count
            cdPlayTracks = @($cdAudio | Where-Object { $_.action -eq 'play' } |
                Select-Object -ExpandProperty value)
            mciRequestCount = $mci.Count
            mciMessages = @($mci | Select-Object -ExpandProperty detail -Unique |
                Sort-Object)
            aviTargets = @($avi | Where-Object { $_.action -eq 'open' } |
                Select-Object -ExpandProperty target -Unique | Sort-Object)
            musicHelperRequestCount = $helper.Count
            everyRequestMuted = (@($events | Where-Object { $_.muted -ne 1 }).Count -eq 0)
        }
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

    function Get-LatestRenderedUnitPositions {
        $trace = [string] (Get-RuntimeTraceText)
        if ([string]::IsNullOrEmpty($trace)) { return @{} }
        $tailLength = [Math]::Min(1048576, $trace.Length)
        $traceTail = $trace.Substring($trace.Length - $tailLength)
        $matches = [regex]::Matches(
            $traceTail,
            '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
            'unit=(?<unit>\d+)\r?$')
        $positions = @{}
        $seen = @{}
        for ($index = $matches.Count - 1; $index -ge 0; $index--) {
            $match = $matches[$index]
            $unit = [int] $match.Groups['unit'].Value
            if ($seen.ContainsKey($unit)) { break }
            $seen[$unit] = $true
            $positions[$unit] = [pscustomobject] @{
                X = [int] $match.Groups['x'].Value
                Y = [int] $match.Groups['y'].Value
            }
        }
        Write-Output -NoEnumerate $positions
    }

    function Invoke-StoryMouseClick {
        param(
            [Nullable[int]] $X = $null,
            [Nullable[int]] $Y = $null,
            [switch] $Synchronous,
            [switch] $WaitForMapCursor,
            [switch] $SyntheticCursor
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
        # Real mouse clicks are preceded by WM_MOUSEMOVE. The readable map
        # cursor is recalculated from that message; posting only the button
        # transition can make target selection observe the previous cell.
        $cursorPattern = if ($null -ne $X -and $null -ne $Y) {
            'map-cursor-input mouse={0},{1} ' -f $X, $Y
        } else {
            $null
        }
        $cursorCountBefore = 0
        if ($WaitForMapCursor -and $null -ne $cursorPattern) {
            $cursorCountBefore = ([regex]::Matches(
                (Get-RuntimeTraceText),
                [regex]::Escape($cursorPattern))).Count
        }
        $moveLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0200 `
            -LParam $packedPosition `
            -MoveCursor:($WaitForMapCursor -or $SyntheticCursor) `
            -Activate:$WaitForMapCursor `
            -Post)
        if (-not ($moveLines | Where-Object { "$_" -eq 'sent' })) {
            throw ('story mouse-move command failed: ' +
                ($moveLines -join '; '))
        }
        if ($WaitForMapCursor) {
            $cursorDeadline = (Get-Date).AddSeconds(5)
            $cursorObserved = $false
            do {
                $cursorCountAfter = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    [regex]::Escape($cursorPattern))).Count
                if ($cursorCountAfter -gt $cursorCountBefore) {
                    $cursorObserved = $true
                    break
                }
                Start-Sleep -Milliseconds 50
            } while ((Get-Date) -lt $cursorDeadline)
            if (-not $cursorObserved) {
                throw ('native map cursor did not consume mouse={0},{1}' -f
                    $X, $Y)
            }
        } else {
            # Story and dialog controls do not read the map cursor. A short
            # delay still preserves the normal move-before-click ordering.
            Start-Sleep -Milliseconds 120
        }
        if ($Synchronous) {
            $clickLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -LParam $packedPosition `
                -MoveCursor:($WaitForMapCursor -or $SyntheticCursor) `
                -LeftClick `
                -Activate)
        } else {
            $clickLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -LParam $packedPosition `
                    -MoveCursor:($WaitForMapCursor -or $SyntheticCursor) `
                -LeftClick `
                -Post `
                -Activate)
        }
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
            $Query,
            [int] $NestedDepth = 0
        )
        if ($null -eq $Query -or $Query.Rows -lt 1 -or $Query.PanelX -lt 0) {
            throw 'dialog action query has no clickable first row'
        }
        if ($NestedDepth -gt 8) {
            throw 'dialog action queries nested more than eight levels'
        }

        $beforeSequenceCommands = ([regex]::Matches(
            $storyTrace, 'sequence-command code=')).Count
        $beforeCampaignStages = ([regex]::Matches(
            $storyTrace, '(?m)^campaign-transition stage=')).Count
        $beforeHoverBegins = ([regex]::Matches(
            $storyTrace, 'hover-wait phase=begin')).Count
        $beforeDialogSelections = ([regex]::Matches(
            $storyTrace, 'dialog-action-query selected=')).Count
        $beforeDialogQueries = ([regex]::Matches(
            $storyTrace, 'dialog-action-query rows=')).Count
        $choiceIndex = 0
        if ($env:CAOCAO_GATE_STORY_CHOICE_INDEX) {
            $choiceIndex = [int] $env:CAOCAO_GATE_STORY_CHOICE_INDEX
        }
        if ($choiceIndex -lt 0 -or $choiceIndex -ge $Query.Rows) {
            throw ('story choice index {0} is outside the {1} available rows' -f
                $choiceIndex, $Query.Rows)
        }
        $choiceRow = if ($choiceIndex -eq 0) {
            $Query.Row0
        } elseif ($choiceIndex -eq 1) {
            $Query.Row1
        } else {
            $Query.Row2
        }
        $choiceX = $Query.PanelX + 24
        $choiceY = $choiceRow + 4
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
            $afterDialogQueries = ([regex]::Matches(
                $script:storyTrace, 'dialog-action-query rows=')).Count
            # Campaign transitions can publish another blocking completion
            # prompt while the caller is still waiting for the previous
            # query's surrounding sequence to resume. Resolve that newly
            # rendered native query instead of waiting for a hover boundary
            # that cannot occur until it has been answered.
            if ($afterDialogQueries -gt $beforeDialogQueries) {
                $nestedQuery = Get-LatestDialogActionQuery `
                    -TraceText $script:storyTrace
                if ($null -ne $nestedQuery -and
                        $nestedQuery.Rows -ge 1 -and
                        $nestedQuery.PanelX -ge 0) {
                    Write-Output (('nested native dialog query: ' +
                        'depth={0} panel_x={1} row0={2}') -f
                        ($NestedDepth + 1), $nestedQuery.PanelX,
                        $nestedQuery.Row0)
                    Invoke-DialogFirstChoice `
                        -Query $nestedQuery `
                        -NestedDepth ($NestedDepth + 1)
                    $beforeSequenceCommands = ([regex]::Matches(
                        $script:storyTrace,
                        'sequence-command code=')).Count
                    $beforeCampaignStages = ([regex]::Matches(
                        $script:storyTrace,
                        '(?m)^campaign-transition stage=')).Count
                    $beforeHoverBegins = ([regex]::Matches(
                        $script:storyTrace,
                        'hover-wait phase=begin')).Count
                    $beforeDialogQueries = ([regex]::Matches(
                        $script:storyTrace,
                        'dialog-action-query rows=')).Count
                    $choiceDeadline = (Get-Date).AddSeconds(15)
                    continue
                }
            }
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

    if ($ExerciseApplicationMenuExtensions) {
        $appendDeadline = (Get-Date).AddSeconds(10)
        do {
            if (-not (Get-Process -Id $gameProcessId `
                    -ErrorAction SilentlyContinue)) {
                throw 'game exited before application menu extensions appeared'
            }
            $appendCount = ([regex]::Matches(
                (Get-RuntimeTraceText),
                'amext:append:5')).Count
            if ($appendCount -eq 0) {
                Start-Sleep -Milliseconds 100
            }
        } while ($appendCount -eq 0 -and (Get-Date) -lt $appendDeadline)
        if ($appendCount -eq 0) {
            throw 'production title menu did not append the five speed options'
        }

        $speedSelections = @(
            [ordered] @{ percent = 50; command = 0xC100 },
            [ordered] @{ percent = 100; command = 0xC101 },
            [ordered] @{ percent = 200; command = 0xC102 },
            [ordered] @{ percent = 300; command = 0xC103 },
            [ordered] @{ percent = 500; command = 0xC104 }
        )
        foreach ($selection in $speedSelections) {
            $speedPattern = 'amext:speed:' +
                $selection.percent
            $speedCountBefore = ([regex]::Matches(
                (Get-RuntimeTraceText),
                [regex]::Escape($speedPattern))).Count
            $commandLines = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0111 `
                -WParam $selection.command)
            if (-not ($commandLines | Where-Object { "$_" -eq 'sent' })) {
                throw ('application menu command failed for ' +
                    "$($selection.percent)%: " + ($commandLines -join '; '))
            }

            $speedDeadline = (Get-Date).AddSeconds(5)
            do {
                if (-not (Get-Process -Id $gameProcessId `
                        -ErrorAction SilentlyContinue)) {
                    throw ('game exited while selecting ' +
                        "$($selection.percent)% speed")
                }
                $speedCountAfter = ([regex]::Matches(
                    (Get-RuntimeTraceText),
                    [regex]::Escape($speedPattern))).Count
                if ($speedCountAfter -eq $speedCountBefore) {
                    Start-Sleep -Milliseconds 100
                }
            } while ($speedCountAfter -eq $speedCountBefore -and
                (Get-Date) -lt $speedDeadline)
            if ($speedCountAfter -eq $speedCountBefore) {
                throw ('application menu did not apply ' +
                    "$($selection.percent)% speed")
            }
            Write-Output ('runtime checkpoint: global speed ' +
                "$($selection.percent)% applied through WM_COMMAND")
        }

        $normalLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0xC101)
        if (-not ($normalLines | Where-Object { "$_" -eq 'sent' })) {
            throw 'application menu did not restore normal speed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after exercising speed commands')

        $editorOpenLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0xC200 `
            -Post)
        if (-not ($editorOpenLines | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class editor command failed: ' +
                ($editorOpenLines -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'class=CaocaoUnitClassEditor .*visible=True'
        } 'the unit-class attack-range editor')

        $editorListCountFile = Join-Path $root `
            'build-win32\background-logs\editor-class-count.txt'
        [void] (& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC201 `
            -Message 0x018B `
            -ResultFile $editorListCountFile `
            -PrintResult)
        $editorListCount = (Get-Content -LiteralPath $editorListCountFile `
            -Raw).Trim()
        if ($editorListCount -ne '53') {
            throw ('unit-class editor did not contain 53 classes: ' +
                $editorListCount)
        }
        $editorRangeCountFile = Join-Path $root `
            'build-win32\background-logs\editor-range-count.txt'
        [void] (& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC202 `
            -Message 0x0146 `
            -ResultFile $editorRangeCountFile `
            -PrintResult)
        $editorRangeCount = (Get-Content -LiteralPath $editorRangeCountFile `
            -Raw).Trim()
        if ($editorRangeCount -ne '16') {
            throw ('unit-class editor did not contain 16 attack-range ' +
                'shapes: ' + $editorRangeCount)
        }

        $selectClass = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC201 `
            -Message 0x0186 `
            -WParam 0)
        if (-not ($selectClass | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class selection failed: ' + ($selectClass -join '; '))
        }
        $classChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 0x0001C201)
        if (-not ($classChanged | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class selection notification failed: ' +
                ($classChanged -join '; '))
        }
        $selectRange = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0xC202 `
            -Message 0x014E `
            -WParam 15)
        if (-not ($selectRange | Where-Object { "$_" -eq 'sent' })) {
            throw ('attack-range selection failed: ' +
                ($selectRange -join '; '))
        }
        $rangeChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 0x0001C202)
        if (-not ($rangeChanged | Where-Object { "$_" -eq 'sent' })) {
            throw ('attack-range notification failed: ' +
                ($rangeChanged -join '; '))
        }
        $applyEditor = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 0xC201 `
            -Message 0x0111 `
            -WParam 1)
        if (-not ($applyEditor | Where-Object { "$_" -eq 'sent' })) {
            throw ('unit-class editor apply failed: ' +
                ($applyEditor -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            -not ($windows -match 'class=CaocaoUnitClassEditor .*visible=True')
        } 'the unit-class editor to close')
        $editorTrace = Get-RuntimeTraceText
        if ($editorTrace -notmatch 'amext:editor:apply:53' -or
            $editorTrace -notmatch 'amext:editor:class=0:range=15' -or
            $editorTrace -notmatch 'amext:editor:close') {
            throw ('unit-class editor did not apply and read back all 53 ' +
                'class records')
        }
        Write-Output ('runtime checkpoint: unit-class editor applied ' +
            'range 15 to class 0')
        $applicationMenuExtensionsExercised = $true
        $applicationMenuExtensionEvidence = [ordered] @{
            speedOptionCount = 5
            exercisedSpeeds = @(50, 100, 200, 300, 500)
            restoredSpeed = 100
            command = 'WM_COMMAND'
            unitClassEditor = [ordered] @{
                classCount = 53
                attackRangeCount = 16
                editedClass = 0
                appliedAttackRange = 15
            }
        }
        Write-Output 'runtime checkpoint: application menu extensions restored to 1x'
    }

    if ($ExerciseEnvironmentDialog) {
        $environmentOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentOpen | Where-Object { $_ -match '^\d+$' })) {
            throw ('environment-dialog command failed: ' +
                ($environmentOpen -join '; '))
        }
        $environmentWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the environment dialog'
        Write-Output 'runtime checkpoint: environment dialog ready'

        $environmentToggleId = 0x40D
        $environmentStateFile = Join-Path $root `
            'build-win32\background-logs\environment-check-state.txt'
        $environmentOriginal = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        if (-not ($environmentOriginal | Where-Object {
                    $_ -match '^[012]$' })) {
            throw ('environment check state query failed: ' +
                ($environmentOriginal -join '; '))
        }
        $environmentOriginal = [int] ($environmentOriginal |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        $environmentToggle = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F5)
        if (-not ($environmentToggle | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment toggle failed: ' +
                ($environmentToggle -join '; '))
        }
        $environmentExpected = if ($environmentOriginal -eq 0) { 1 } else { 0 }
        $environmentChanged = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentChanged = [int] ($environmentChanged |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentChanged -ne $environmentExpected) {
            throw ('environment control did not toggle: original=' +
                $environmentOriginal + ' current=' + $environmentChanged)
        }
        $environmentApply = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($environmentApply | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment apply failed: ' +
                ($environmentApply -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after applying environment settings')
        $environmentStateApplied = $true
        Write-Output 'runtime checkpoint: environment state applied'

        $environmentReopen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentReopen | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment reopen failed: ' +
                ($environmentReopen -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the reopened environment dialog')
        $environmentPersisted = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentPersisted = [int] ($environmentPersisted |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentPersisted -ne $environmentExpected) {
            throw ('environment state was not applied: expected=' +
                $environmentExpected + ' current=' + $environmentPersisted)
        }
        $environmentRestoreToggle = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F5)
        if (-not ($environmentRestoreToggle | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment restore toggle failed: ' +
                ($environmentRestoreToggle -join '; '))
        }
        $environmentRestoreApply = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($environmentRestoreApply | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('environment restore apply failed: ' +
                ($environmentRestoreApply -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after restoring environment settings')
        $environmentStateRestored = $true
        Write-Output 'runtime checkpoint: environment state restored'

        $environmentFinalOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1058 `
            -Message 0x00F5)
        if (-not ($environmentFinalOpen | Where-Object {
                    $_ -match '^\d+$' })) {
            throw ('final environment open failed: ' +
                ($environmentFinalOpen -join '; '))
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=2 class=Button .* visible=True'
        } 'the final environment dialog')
        $environmentFinalState = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId $environmentToggleId `
            -Message 0x00F0 `
            -ResultFile $environmentStateFile `
            -PrintResult)
        $environmentFinalState = [int] ($environmentFinalState |
            Where-Object { $_ -match '^[012]$' } | Select-Object -First 1)
        if ($environmentFinalState -ne $environmentOriginal) {
            throw ('environment state was not restored: expected=' +
                $environmentOriginal + ' current=' + $environmentFinalState)
        }
        $environmentCancel = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 2 `
            -Message 0x00F5)
        if (-not ($environmentCancel | Where-Object { $_ -match '^\d+$' })) {
            throw ('environment-dialog cancel failed: ' +
                ($environmentCancel -join '; '))
        }
        $environmentReturn = Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=2 class=Button .* visible=True' -and
                $windows -match 'id=1027 class=Button .* visible=True'
        } 'the title menu after closing the environment dialog'
        if ($environmentReturn -notmatch 'id=1027 class=Button .* visible=True') {
            throw 'title menu did not return after the environment dialog closed'
        }
        $environmentDialogExercised = $true
        Write-Output 'runtime checkpoint: environment dialog closed and title restored'
    }

    if ($ExerciseLoadProgressDialog -or $ExerciseLoadGame) {
        $loadOpen = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1028 `
            -Message 0x00F5)
        if (-not ($loadOpen | Where-Object { $_ -match '^\d+$' })) {
            throw ('load-progress command failed: ' + ($loadOpen -join '; '))
        }
        $loadWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the load-progress dialog'
        if ($loadWindows -notmatch
                'id=1487[^\r\n]*items=10') {
            throw 'load-progress dialog did not expose 10 list rows'
        }
        $loadProgressDialogExercised = $true
        Write-Output 'runtime checkpoint: load-progress dialog exposed 10 rows'

        if ($ExerciseLoadGame) {
            # Cross-process custom WM_NOTIFY is rejected by USER32. The
            # trace-only in-process hook submits the same native notification
            # from the game thread for the selected save row.
            & $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 0 `
                -WindowMatchControlId 113 `
                -Message 0x0804C `
                -WParam $LoadSlotIndex `
                -Post
            $confirmWindows = Wait-ForGameState {
                param($windows)
                $windows -match 'id=6 class=Button title=.* visible=True'
            } 'the native load confirmation dialog'
            Write-Output 'runtime checkpoint: native load confirmation opened'

            $beforeLoadRenderUnits = ([regex]::Matches(
                (Get-RuntimeTraceText), 'render-map-unit ')).Count
            $beforeLoadSequenceCommands = ([regex]::Matches(
                (Get-RuntimeTraceText), 'sequence-command code=')).Count
            $confirmLoad = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 6 `
                -Message 0x00F5)
            if (-not ($confirmLoad | Where-Object { $_ -match '^\d+$' })) {
                throw ('load confirmation failed: ' +
                    ($confirmLoad -join '; '))
            }
            $loadedWindows = Wait-ForGameState {
                param($windows)
                $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                    $windows -notmatch 'id=1027 class=Button .* visible=True' -and
                    $windows -match 'window=\d+ class=三国志曹操传 .* visible=True'
            } ('the loaded stage after accepting save slot ' +
                ($LoadSlotIndex + 1))
            $loadedRenderDeadline = (Get-Date).AddSeconds(15)
            do {
                Start-Sleep -Milliseconds 100
                $loadedTrace = Get-RuntimeTraceText
                $loadedRenderUnits = ([regex]::Matches(
                    $loadedTrace, 'render-map-unit ')).Count
                $loadedSequenceCommands = ([regex]::Matches(
                    $loadedTrace, 'sequence-command code=')).Count
                if ($loadedRenderUnits -gt $beforeLoadRenderUnits -or
                        $loadedSequenceCommands -gt
                            $beforeLoadSequenceCommands) {
                    break
                }
            } while ((Get-Date) -lt $loadedRenderDeadline)
            if ($loadedRenderUnits -le $beforeLoadRenderUnits -and
                    $loadedSequenceCommands -le
                        $beforeLoadSequenceCommands) {
                throw (('save slot {0} closed the menus but rendered no ' +
                    'map units or resumed its story sequence') -f
                    ($LoadSlotIndex + 1))
            }
            $loadGameExercised = $true
            Write-Output ('runtime checkpoint: save slot {0} loaded and title menu closed' -f
                ($LoadSlotIndex + 1))
        } else {
            $loadCancel = @(& $controlInvoker `
                -ProcessId $gameProcessId `
                -DesktopName $desktopName `
                -ControlId 2 `
                -Message 0x00F5)
            if (-not ($loadCancel | Where-Object { $_ -match '^\d+$' })) {
                throw ('load-progress cancel failed: ' + ($loadCancel -join '; '))
            }
            $loadReturn = Wait-ForGameState {
                param($windows)
                $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                    $windows -match 'id=1027 class=Button .* visible=True'
            } 'the title menu after closing the load-progress dialog'
            Write-Output 'runtime checkpoint: load-progress dialog closed and title restored'
        }
    }

    if ($ExerciseLoadGame -and -not $loadGameExercised) {
        throw 'load-game gate completed without loading a save slot'
    }

    if ($ExerciseSaveGame) {
        $saveSlotIndex = 0
        $saveArtifactNames = @('Sv00d.e5s', 'Sv00e.e5s', 'Sv00s.e5s')
        $saveArtifactsBefore = @{}
        $sourceSaveArtifactsBefore = @{}
        foreach ($artifactName in $saveArtifactNames) {
            $workArtifact = Join-Path $nativeDirectoryPath $artifactName
            $sourceArtifact = Join-Path $sourceNativeDirectoryPath $artifactName
            if (-not (Test-Path -LiteralPath $workArtifact) -or
                    -not (Test-Path -LiteralPath $sourceArtifact)) {
                throw 'save round-trip artifact missing'
            }
            $saveArtifactsBefore[$artifactName] = [pscustomobject] @{
                LastWriteTimeUtc = (Get-Item -LiteralPath $workArtifact).LastWriteTimeUtc
                Sha256 = (Get-FileHash -LiteralPath $workArtifact -Algorithm SHA256).Hash
            }
            $sourceSaveArtifactsBefore[$artifactName] =
                (Get-FileHash -LiteralPath $sourceArtifact -Algorithm SHA256).Hash
        }
        $saveCommand = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x0065 `
            -Post)
        if (-not ($saveCommand | Where-Object { $_ -eq 'sent' })) {
            throw 'save-progress command failed'
        }
        $saveWindows = Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the save-progress dialog'
        if ($saveWindows -notmatch 'id=1487[^\r\n]*items=10') {
            throw 'save-progress dialog did not expose 10 list rows'
        }
        Write-Output 'runtime checkpoint: save-progress dialog exposed 10 rows'

        & $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $saveSlotIndex `
            -Post
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the native save confirmation dialog')
        Write-Output 'runtime checkpoint: native save confirmation opened'

        $confirmSave = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmSave | Where-Object { $_ -match '^\d+$' })) {
            throw 'save confirmation failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1 class=Button .* visible=True'
        } 'the native saved-notice dialog')
        Write-Output 'runtime checkpoint: native saved-notice dialog opened'
        $dismissSavedNotice = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 1 `
            -Message 0x00F5)
        if (-not ($dismissSavedNotice | Where-Object { $_ -match '^\d+$' })) {
            throw 'saved-notice dismissal failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'class=HexMapName title='
        } 'the loaded stage after saving')
        $saveArtifactsAfter = @{}
        foreach ($artifactName in $saveArtifactNames) {
            $workArtifact = Join-Path $nativeDirectoryPath $artifactName
            $sourceArtifact = Join-Path $sourceNativeDirectoryPath $artifactName
            $workItem = Get-Item -LiteralPath $workArtifact
            $afterHash = (Get-FileHash -LiteralPath $workArtifact `
                -Algorithm SHA256).Hash
            if ($workItem.LastWriteTimeUtc -le
                    $saveArtifactsBefore[$artifactName].LastWriteTimeUtc) {
                throw 'save artifact was not written'
            }
            $sourceHash = (Get-FileHash -LiteralPath $sourceArtifact `
                -Algorithm SHA256).Hash
            if ($sourceHash -ne $sourceSaveArtifactsBefore[$artifactName]) {
                throw 'save modified a source artifact'
            }
            $saveArtifactsAfter[$artifactName] = [pscustomobject] @{
                LastWriteTimeUtc = $workItem.LastWriteTimeUtc
                Sha256 = $afterHash
            }
        }
        Write-Output 'runtime checkpoint: isolated save artifacts written'

        $loadSavedCommand = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x0066 `
            -Post)
        if (-not ($loadSavedCommand | Where-Object { $_ -eq 'sent' })) {
            throw 'saved-slot load command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=1487[^\r\n]*items=10'
        } 'the load dialog for the saved slot')
        & $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0804C `
            -WParam $saveSlotIndex `
            -Post
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match 'id=6 class=Button title=.* visible=True'
        } 'the saved-slot load confirmation')
        $confirmReload = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 6 `
            -Message 0x00F5)
        if (-not ($confirmReload | Where-Object { $_ -match '^\d+$' })) {
            throw 'saved-slot reload failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch 'id=1487 class=SysListView32 .* visible=True' -and
                $windows -match 'class=HexMapName title='
        } 'the stage after reloading the saved slot')
        $saveGameExercised = $true
        Write-Output 'runtime checkpoint: isolated save round-trip reloaded the stage'
    }

    if ($ExerciseSaveGame -and -not $saveGameExercised) {
        throw 'save-game gate completed without a verified round-trip'
    }

    if ($ExerciseInformationMenus) {
        $informationCommand = 0x0069
        $informationDialogTitle = -join [char[]] @(
            0x90E8, 0x961F, 0x60C5, 0x62A5, 0x4E00, 0x89C8)
        $informationCommandLines = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam $informationCommand `
            -Post)
        if (-not ($informationCommandLines | Where-Object { $_ -eq 'sent' })) {
            throw 'information-menu command failed'
        }
        $informationWindows = Wait-ForGameState {
            param($windows)
            $windows -match ('class=#32770 title=' +
                [regex]::Escape($informationDialogTitle) +
                ' .*visible=True') -and
                $windows -match 'id=1026 class=SysListView32 title=List2 .* items=5' -and
                $windows -match 'id=2 class=Button .* visible=True'
        } 'the information menu dialog'
        Write-Output 'runtime checkpoint: information menu dialog opened'
        $closeInformationMenu = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 2 `
            -Message 0x00F5)
        if (-not ($closeInformationMenu | Where-Object { $_ -match '^\d+$' })) {
            throw 'information menu did not close'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -notmatch ('class=#32770 title=' +
                [regex]::Escape($informationDialogTitle) +
                ' .*visible=True') -and
                $windows -match 'class=HexMapName title='
        } 'the stage after closing the information menu')
        Write-Output 'runtime checkpoint: information menu closed and stage restored'

        $itemListTitle = -join [char[]] @(
            0x9053, 0x5177, 0x4E00, 0x89C8)
        $terrainInfoTitle = -join [char[]] @(
            0x5730, 0x5F62, 0x60C5, 0x62A5, 0x4E00, 0x89C8)
        $treasureTitle = -join [char[]] @(
            0x5B9D, 0x7269, 0x56FE, 0x9274)
        $versionTitle = -join [char[]] @(
            0x7248, 0x672C, 0x60C5, 0x62A5)
        $victoryTitle = -join [char[]] @(0x80DC, 0x5229, 0x6761, 0x4EF6)
        $battleMiniMapTitle = -join [char[]] @(
            0x6218, 0x573A, 0x7F29, 0x5C0F, 0x56FE)
        $copyright = 'Copyright (C)  ' + (-join [char[]] @(
            0x682A, 0x5F0F, 0x4F1A, 0x793E)) + ' ' +
            (-join [char[]] @(0x5149, 0x8363)) + ' 1998,1999'
        $informationDialogs = @(
            [ordered] @{
                command = 0x69
                title = $informationDialogTitle
                closeControlId = 2
                listControlId = 1026
                listItemCount = 5
            },
            [ordered] @{
                command = 0x9CD3
                title = $itemListTitle
                closeControlId = 2
                listControlId = 1457
            },
            [ordered] @{
                command = 0x9CD6
                title = $terrainInfoTitle
                closeControlId = 2
                listControlId = 1026
            },
            [ordered] @{
                command = 0x9CD7
                title = $treasureTitle
                closeControlId = 2
                staticControlId = 1437
            },
            [ordered] @{
                command = 0x9C89
                title = $versionTitle
                closeControlId = 2
                copyright = $copyright
            },
            [ordered] @{
                command = 0x6A
                title = $victoryTitle
                closeControlId = 1
                staticControlId = 1332
            }
        )

        foreach ($dialog in $informationDialogs[1..($informationDialogs.Count - 1)]) {
            $required = '(?s)'
            $required += '(?=.*id=' + [string] $dialog.closeControlId +
                ' class=Button [^\r\n]*visible=True)'
            if ($dialog.Contains('listControlId')) {
                $required += '(?=.*id=' + [string] $dialog.listControlId +
                    ' class=SysListView32 [^\r\n]*visible=True)'
            }
            if ($dialog.Contains('staticControlId')) {
                $required += '(?=.*id=' + [string] $dialog.staticControlId +
                    ' class=Static )'
            }
            if ($dialog.Contains('copyright')) {
                $required += '(?=.*title=' +
                    [regex]::Escape($dialog.copyright) + ')'
            }
            [void] (Invoke-NativeCommandDialog `
                -Command $dialog.command `
                -DialogTitle $dialog.title `
                -CloseControlId $dialog.closeControlId `
                -RequiredPattern $required `
                -Description ([string] $dialog.title))
        }

        $showMiniMap = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x006C `
            -Post)
        if (-not ($showMiniMap | Where-Object { $_ -eq 'sent' })) {
            throw 'battle minimap show command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match ('class=SmallMap title=' +
                [regex]::Escape($battleMiniMapTitle) + ' visible=True')
        } 'the battle minimap shown')
        $repeatMiniMap = @(& $controlInvoker `
            -ProcessId $gameProcessId `
            -DesktopName $desktopName `
            -ControlId 0 `
            -WindowMatchControlId 113 `
            -Message 0x0111 `
            -WParam 0x006C `
            -Post)
        if (-not ($repeatMiniMap | Where-Object { $_ -eq 'sent' })) {
            throw 'battle minimap repeat command failed'
        }
        [void] (Wait-ForGameState {
            param($windows)
            $windows -match ('class=SmallMap title=' +
                [regex]::Escape($battleMiniMapTitle) + ' visible=True')
        } 'the battle minimap after the repeat command')
        Write-Output 'runtime checkpoint: battle minimap shown and repeat command kept it visible'

        $informationMenuEvidence = [ordered] @{
            dialogs = $informationDialogs
            battleMinimapShown = $true
            battleMinimapRepeatKeptVisible = $true
            mainDialogListItems = 5
        }
        $informationMenusExercised = 7
    }

    if (-not $ExerciseLoadGame) {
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
                if ($afterDialogQueries -gt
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
                if ($afterDialogQueries -gt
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
                # Command 0x12 ends the dialogue page by opening a choice.
                # The command trace can become visible before the choice has
                # finished drawing, so do not treat that intermediate state as
                # the battle boundary. Resolve the first choice for every story
                # gate; ExerciseStoryChoice only tightens the failure check.
                $choiceReadyDeadline = (Get-Date).AddSeconds(10)
                $choiceQuery = $null
                $choiceQueryCount = 0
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
                if ($choiceQueryCount -gt
                        $script:consumedDialogQueryCount -and
                    $null -ne $choiceQuery -and
                    $choiceQuery.Rows -ge 1) {
                    Start-Sleep -Milliseconds 100
                    Invoke-DialogFirstChoice -Query $choiceQuery
                    ++$storyChoiceCount
                    Write-Output ('story choice count: {0}' -f $storyChoiceCount)
                    continue
                }
                if ($ExerciseStoryChoice) {
                    throw 'first story choice did not finish drawing'
                }
                $storyTerminalReached = $true
                break
            }
            if (-not $readyForClick) {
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
                $initialRenderDeadline = (Get-Date).AddSeconds(30)
                do {
                    $initialSelectionTrace = [string] (Get-RuntimeTraceText)
                    $initialRenderMatches = [regex]::Matches(
                        $initialSelectionTrace,
                        '(?m)^render-map-unit x=(?<x>\d+) y=(?<y>\d+) ' +
                        'unit=(?<unit>\d+)\r?$')
                    if ($initialRenderMatches.Count -ne 0) { break }
                    Start-Sleep -Milliseconds 100
                } while ((Get-Date) -lt $initialRenderDeadline)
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

                if ($ExerciseAttack) {
                    # Move the closest friendly unit to an empty orthogonally
                    # adjacent tile, then exercise the real attack button and
                    # enemy target click. The damage trace comes from the
                    # readable attack resolver and records the target's value
                    # before and after the native settlement boundary.
                    $attackTraceBefore = Get-RuntimeTraceText
                    $attackPositions = Get-LatestRenderedUnitPositions

                    $friendlyUnits = @(0, 15, 16, 17, 21, 22)
                    $confusedUnits = @{}
                    $statusSnapshots = [regex]::Matches(
                        $attackTraceBefore,
                        '(?m)^unit-status-snapshot unit=(?<unit>\d+) ' +
                        'status=(?<status>\d+) flags=(?<flags>\d+) ' +
                        'complete=(?<complete>\d+)\r?$')
                    foreach ($snapshot in $statusSnapshots) {
                        $confusedUnits[[int] $snapshot.Groups['unit'].Value] =
                            (([int] $snapshot.Groups['flags'].Value) -band 8) -ne 0
                    }
                    $allEnemyUnits = @(35..72)
                    $enemyUnits = @($allEnemyUnits | Where-Object {
                        -not $confusedUnits.ContainsKey($_) -or
                            -not $confusedUnits[$_]
                    })
                    if ($enemyUnits.Count -eq 0) {
                        $enemyUnits = $allEnemyUnits
                    }
                    $attackCandidates = @()
                    foreach ($attackUnit in $friendlyUnits) {
                        if (-not $attackPositions.ContainsKey($attackUnit)) {
                            continue
                        }
                        $attackStart = $attackPositions[$attackUnit]
                        foreach ($attackEnemy in $enemyUnits) {
                            if (-not $attackPositions.ContainsKey($attackEnemy)) {
                                continue
                            }
                            $enemyPosition = $attackPositions[$attackEnemy]
                            foreach ($destination in @(
                                [pscustomobject] @{
                                    X = $enemyPosition.X
                                    Y = $enemyPosition.Y - 0x30
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X + 0x30
                                    Y = $enemyPosition.Y
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X
                                    Y = $enemyPosition.Y + 0x30
                                },
                                [pscustomobject] @{
                                    X = $enemyPosition.X - 0x30
                                    Y = $enemyPosition.Y
                                })) {
                                if ($destination.X -lt 0 -or
                                        $destination.Y -lt 0) {
                                    continue
                                }
                                $occupied = $false
                                foreach ($position in $attackPositions.Values) {
                                    if ($position.X -eq $destination.X -and
                                            $position.Y -eq $destination.Y) {
                                        $occupied = $true
                                        break
                                    }
                                }
                                if ($occupied) { continue }
                                $attackCandidates += [pscustomobject] @{
                                    Attacker = $attackUnit
                                    Target = $attackEnemy
                                    StartX = $attackStart.X
                                    StartY = $attackStart.Y
                                    TargetX = $enemyPosition.X
                                    TargetY = $enemyPosition.Y
                                    DestinationX = $destination.X
                                    DestinationY = $destination.Y
                                    AttackerPriority = if ($attackUnit -eq 0) {
                                        0
                                    } else {
                                        1
                                    }
                                    Distance =
                                        [Math]::Abs($attackStart.X - $enemyPosition.X) +
                                        [Math]::Abs($attackStart.Y - $enemyPosition.Y)
                                    MoveDistance =
                                        [Math]::Abs($attackStart.X - $destination.X) +
                                        [Math]::Abs($attackStart.Y - $destination.Y)
                                }
                            }
                        }
                    }
                    $attackCandidates = @($attackCandidates |
                        Sort-Object AttackerPriority, MoveDistance, Distance)
                    if ($attackCandidates.Count -eq 0) {
                        throw 'no friendly unit and enemy target pair was rendered'
                    }

                    # Prefer the main active friendly record, then the cheapest
                    # actual move into attack range. Other rendered friendly
                    # records in this scenario may be status-three allies; the
                    # native state machine correctly rejects those before target
                    # polling. The activation click starts target selection and
                    # the second click performs movement before opening the
                    # post-movement action menu.
                    $attackChoices = @($attackCandidates |
                        Where-Object { $_.Attacker -eq 0 } |
                        Sort-Object MoveDistance, Distance)
                    if ($attackChoices.Count -eq 0) {
                        $attackChoices = @($attackCandidates |
                            Sort-Object AttackerPriority, MoveDistance, Distance)
                    }
                    $attackChoice = @($attackChoices | Select-Object -First 1)
                    $attackUnit = $attackChoice[0].Attacker
                    $attackStart = [pscustomobject] @{
                        X = $attackChoice[0].StartX
                        Y = $attackChoice[0].StartY
                    }
                    $attackDestination = [pscustomobject] @{
                        X = $attackChoice[0].DestinationX
                        Y = $attackChoice[0].DestinationY
                    }
                    $attackTarget = [int] $attackChoice[0].Target
                    $attackEnemyPosition = [pscustomobject] @{
                        X = $attackChoice[0].TargetX
                        Y = $attackChoice[0].TargetY
                    }
                    Write-Output (('attack exercise selected: unit={0} target={1} destination={2},{3}' -f
                        $attackUnit, $attackTarget, $attackDestination.X,
                        $attackDestination.Y))
                    Invoke-StoryMouseClick `
                        -X $attackStart.X `
                        -Y $attackStart.Y `
                        -WaitForMapCursor

                    Start-Sleep -Milliseconds 750
                    $initialAttackWindows = Get-GameWindows
                    if ($initialAttackWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'unit activation click was consumed as a destination before movement'
                    }

                    $attackTraceAfterMove = ''
                    $attackMoved = $false
                    $attackSelectionActive = $true
                    foreach ($candidateAttack in $attackChoices) {
                        if (-not $attackSelectionActive) {
                            Invoke-StoryMouseClick `
                                -X $attackStart.X `
                                -Y $attackStart.Y `
                                -WaitForMapCursor
                            Start-Sleep -Milliseconds 500
                            $attackSelectionActive = $true
                        }

                        $candidateDestination = [pscustomobject] @{
                            X = [int] $candidateAttack.DestinationX
                            Y = [int] $candidateAttack.DestinationY
                        }
                        $attackTargetBeforeMove = ([regex]::Matches(
                            (Get-RuntimeTraceText),
                            'selected-unit-action target-select result=1')).Count
                        $attackFailuresBeforeMove = ([regex]::Matches(
                            (Get-RuntimeTraceText),
                            'selected-unit-action target-select result=0')).Count
                        Invoke-StoryMouseClick `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y `
                            -WaitForMapCursor

                        $attackMenuDeadline = (Get-Date).AddSeconds(5)
                        do {
                            if (-not (Get-Process -Id $gameProcessId `
                                    -ErrorAction SilentlyContinue)) {
                                throw 'game exited while opening the attack action menu'
                            }
                            Start-Sleep -Milliseconds 100
                            $attackTraceAfterMove = Get-RuntimeTraceText
                            $attackTargetAfterMove = ([regex]::Matches(
                                $attackTraceAfterMove,
                                'selected-unit-action target-select result=1')).Count
                            if ($attackTargetAfterMove -gt
                                    $attackTargetBeforeMove) {
                                $attackDestinationRendered = [regex]::IsMatch(
                                    $attackTraceAfterMove,
                                    ('(?m)^render-map-unit x={0} y={1} unit={2}\r?$' -f
                                        $candidateDestination.X,
                                        $candidateDestination.Y,
                                        $attackUnit))
                                $attackWindows = Get-GameWindows
                                if ($attackDestinationRendered -and
                                        $attackWindows -match
                                        'id=1287 class=Button .* visible=True') {
                                    $attackDestination = $candidateDestination
                                    $attackTarget = [int] $candidateAttack.Target
                                    $attackEnemyPosition = [pscustomobject] @{
                                        X = [int] $candidateAttack.TargetX
                                        Y = [int] $candidateAttack.TargetY
                                    }
                                    $attackMoved = $true
                                    break
                                }
                            }
                            $attackFailuresAfterMove = ([regex]::Matches(
                                $attackTraceAfterMove,
                                'selected-unit-action target-select result=0')).Count
                            if ($attackFailuresAfterMove -gt
                                    $attackFailuresBeforeMove) {
                                $attackSelectionActive = $false
                                break
                            }
                        } while ((Get-Date) -lt $attackMenuDeadline)
                        if ($attackMoved) { break }
                    }
                    if (-not $attackMoved) {
                        throw 'friendly unit did not move to its attack position and open the action menu'
                    }

                    $attackInputBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        'selected-unit-action input=1')).Count
                    $attackSelectionReadyBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        'unit-action-selection ready unit=')).Count
                    $attackAcceptedBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        'unit-action-selection accepted unit=')).Count
                    $attackDamageBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        'action-panel-attack-damage attacker=')).Count
                    $attackRenderBefore = ([regex]::Matches(
                        $attackTraceAfterMove, 'render-map-unit ')).Count
                    $attackHoverBefore = ([regex]::Matches(
                        $attackTraceAfterMove, 'hover-wait phase=begin')).Count
                    $attackBranchBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        ('(?m)^battle-action-branch actor=' +
                            [string] $attackUnit + ' '))).Count
                    $attackTintBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        ('(?m)^battle-action-tint actor=' +
                            [string] $attackUnit + ' '))).Count
                    $attackClassedHoldBefore = ([regex]::Matches(
                        $attackTraceAfterMove,
                        ('(?m)^battle-action-classed-hold actor=' +
                            [string] $attackUnit + ' '))).Count

                    $attackActionPosition = ((10 -band 0xffff) -shl 16) -bor
                        (40 -band 0xffff)
                    $attackButtonLines = @(& $controlInvoker `
                        -ProcessId $gameProcessId `
                        -DesktopName $desktopName `
                        -ControlId 1287 `
                        -WindowMatchControlId 1287 `
                        -LParam $attackActionPosition `
                        -LeftClick `
                        -Post `
                        -Activate)
                    if (-not ($attackButtonLines |
                            Where-Object { $_ -eq 'sent' })) {
                        throw ('attack action failed: ' +
                            ($attackButtonLines -join '; '))
                    }

                    $attackInputDeadline = (Get-Date).AddSeconds(12)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackInputAfter = ([regex]::Matches(
                            $attackTraceAfterInput,
                            'selected-unit-action input=1')).Count
                        if ($attackInputAfter -gt $attackInputBefore) { break }
                    } while ((Get-Date) -lt $attackInputDeadline)
                    if ($attackInputAfter -le $attackInputBefore) {
                        throw 'native attack button did not enter special action selection'
                    }

                    $attackSelectionDeadline = (Get-Date).AddSeconds(20)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackSelectionReadyAfter = ([regex]::Matches(
                            $attackTraceAfterInput,
                            'unit-action-selection ready unit=')).Count
                        if ($attackSelectionReadyAfter -gt
                                $attackSelectionReadyBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackSelectionDeadline)
                    if ($attackSelectionReadyAfter -le
                            $attackSelectionReadyBefore) {
                        throw 'attack target range did not become ready'
                    }

                    $latestSelectionPositions = Get-LatestRenderedUnitPositions
                    $attackTargetChoices = @($enemyUnits |
                        Where-Object { $latestSelectionPositions.ContainsKey($_) } |
                        ForEach-Object {
                            $position = $latestSelectionPositions[$_]
                            [pscustomobject] @{
                                Unit = $_
                                X = $position.X
                                Y = $position.Y
                                Distance =
                                    [Math]::Abs($position.X - $attackDestination.X) +
                                    [Math]::Abs($position.Y - $attackDestination.Y)
                            }
                        } | Sort-Object Distance)
                    $attackAccepted = $false
                    foreach ($targetChoice in $attackTargetChoices) {
                        $attackClicksBefore = ([regex]::Matches(
                            $attackTraceAfterInput,
                            'unit-action-selection click unit=')).Count
                        Invoke-StoryMouseClick `
                            -X $targetChoice.X `
                            -Y $targetChoice.Y `
                            -Synchronous `
                            -WaitForMapCursor
                        $attackChoiceDeadline = (Get-Date).AddSeconds(5)
                        do {
                            Start-Sleep -Milliseconds 100
                            $attackTraceAfterInput = Get-RuntimeTraceText
                            $attackClicksAfter = ([regex]::Matches(
                                $attackTraceAfterInput,
                                'unit-action-selection click unit=')).Count
                            $attackAcceptedAfter = ([regex]::Matches(
                                $attackTraceAfterInput,
                                'unit-action-selection accepted unit=')).Count
                            if ($attackClicksAfter -gt $attackClicksBefore) {
                                break
                            }
                        } while ((Get-Date) -lt $attackChoiceDeadline)
                        if ($attackClicksAfter -le $attackClicksBefore) {
                            continue
                        }
                        if ($attackAcceptedAfter -gt $attackAcceptedBefore) {
                            $attackAccepted = $true
                            $attackTarget = [int] $targetChoice.Unit
                            $attackEnemyPosition = [pscustomobject] @{
                                X = $targetChoice.X
                                Y = $targetChoice.Y
                            }
                            break
                        }
                    }
                    if (-not $attackAccepted) {
                        throw 'no rendered enemy target was accepted by attack range selection'
                    }

                    # The native action sequence publishes a fresh hover wait
                    # after accepting the target. Do not send the release while
                    # target selection is still unwinding: the original loop
                    # would consume it as another selection input.
                    $attackHoverDeadline = (Get-Date).AddSeconds(20)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfterInput = Get-RuntimeTraceText
                        $attackHoverAfterAccept = ([regex]::Matches(
                            $attackTraceAfterInput,
                            'hover-wait phase=begin')).Count
                        if ($attackHoverAfterAccept -gt $attackHoverBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackHoverDeadline)
                    if ($attackHoverAfterAccept -le $attackHoverBefore) {
                        throw 'attack sequence did not publish its native hover wait'
                    }
                    $battleActionFramePattern =
                        '(?m)^battle-action-frame actor=' +
                        [string] $attackUnit +
                        ' selected=' + [string] $attackTarget +
                        ' frame=(?<frame>\d+) ' +
                        'actor-cell=(?<actor_x>-?\d+),(?<actor_y>-?\d+) ' +
                        'selected-cell=(?<selected_x>-?\d+),(?<selected_y>-?\d+)\r?$'
                    $attackCardFramePattern =
                        '(?m)^action-card-frame unit=' +
                        [string] $attackTarget +
                        ' mode=(?<mode>\d+) frame=(?<frame>\d+) ' +
                        'attack=(?<attack>\d+) movement=(?<movement>\d+)\r?$'
                    Invoke-StoryMouseClick `
                        -X $attackEnemyPosition.X `
                        -Y $attackEnemyPosition.Y `
                        -Synchronous `
                        -SyntheticCursor

                    # Normal attacks settle through the native action-panel
                    # HP cap. The action-sound family 0x3f path is the special
                    # attack presentation and is not a universal normal-attack
                    # damage oracle.
                    $attackDamageDeadline = (Get-Date).AddSeconds(60)
                    do {
                        if (-not (Get-Process -Id $gameProcessId `
                                -ErrorAction SilentlyContinue)) {
                            throw 'game exited while resolving an attack'
                        }
                        Start-Sleep -Milliseconds 100
                        $attackTraceAfter = Get-RuntimeTraceText
                        $attackDamageAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            'action-panel-attack-damage attacker=')).Count
                        if ($attackDamageAfter -gt $attackDamageBefore) {
                            break
                        }
                    } while ((Get-Date) -lt $attackDamageDeadline)
                    if ($attackDamageAfter -le $attackDamageBefore) {
                        throw 'enemy target did not reach native HP settlement'
                    }
                    $damageMatches = [regex]::Matches(
                        $attackTraceAfter,
                        '(?m)^action-panel-attack-damage ' +
                        'attacker=(?<attacker>\d+) ' +
                        'defender=(?<target>\d+) before=(?<before>\d+) ' +
                        'requested=(?<requested>\d+) after=(?<after>\d+)\r?$')
                    $damageMatches = @($damageMatches | Where-Object {
                        [int] $_.Groups['target'].Value -eq $attackTarget -and
                            [uint32] $_.Groups['after'].Value -lt
                                [uint32] $_.Groups['before'].Value
                    })
                    if ($damageMatches.Count -eq 0) {
                        throw 'attack trace did not contain structured damage evidence'
                    }
                    $damageMatch = $damageMatches[$damageMatches.Count - 1]
                    $damageBeforeValue = [uint32] $damageMatch.Groups['before'].Value
                    $damageAfterValue = [uint32] $damageMatch.Groups['after'].Value
                    $damageAttacker = [int] $damageMatch.Groups['attacker'].Value
                    $damageTarget = [int] $damageMatch.Groups['target'].Value
                    if ($damageAttacker -ne $attackUnit) {
                        throw ('attack resolver used unit {0}, expected {1}' -f
                            $damageAttacker, $attackUnit)
                    }
                    if ($damageTarget -ne $attackTarget) {
                        throw ('attack resolver targeted unit {0}, expected {1}' -f
                            $damageTarget, $attackTarget)
                    }
                    if ($damageAfterValue -ge $damageBeforeValue) {
                        throw ('attack did not reduce target value: {0}->{1}' -f
                            $damageBeforeValue, $damageAfterValue)
                    }

                    $allBattleActionFrames = [regex]::Matches(
                        $attackTraceAfter, $battleActionFramePattern)
                    $attackAnimation = $null
                    for ($frameStart = 0;
                            $frameStart -le $allBattleActionFrames.Count - 27;
                            ++$frameStart) {
                        $candidateFrames = @(
                            $allBattleActionFrames[
                                $frameStart..($frameStart + 26)])
                        $sequential = $true
                        for ($frameOffset = 0; $frameOffset -lt 27;
                                ++$frameOffset) {
                            if ([int] $candidateFrames[$frameOffset].
                                    Groups['frame'].Value -ne $frameOffset) {
                                $sequential = $false
                                break
                            }
                        }
                        if (-not $sequential) { continue }
                        $selectedCells = @(
                            $candidateFrames | ForEach-Object {
                                '{0},{1}' -f
                                    $_.Groups['selected_x'].Value,
                                    $_.Groups['selected_y'].Value
                            } | Sort-Object -Unique)
                        $actorCells = @(
                            $candidateFrames | ForEach-Object {
                                '{0},{1}' -f
                                    $_.Groups['actor_x'].Value,
                                    $_.Groups['actor_y'].Value
                            } | Sort-Object -Unique)
                        if ($selectedCells.Count -ne 1 -or
                                $actorCells.Count -ne 1) {
                            continue
                        }
                        $attackAnimation = [pscustomobject] @{
                            Frames = $candidateFrames
                            SelectedCell = $selectedCells[0]
                            ActorCell = $actorCells[0]
                        }
                    }
                    if ($null -eq $attackAnimation) {
                        throw ('attack did not execute 27 stable battle-animation ' +
                            'frames for unit {0} against unit {1}' -f
                            $attackUnit, $attackTarget)
                    }
                    $attackBranchPattern =
                        '(?m)^battle-action-branch actor=' +
                        [string] $attackUnit +
                        ' classed=(?<classed>[01]) special=(?<special>[01])\r?$'
                    $attackBranchMatches = @(
                        [regex]::Matches($attackTraceAfter, $attackBranchPattern))
                    if ($attackBranchMatches.Count -le $attackBranchBefore) {
                        throw 'attack did not publish its frame-8 action branch'
                    }
                    $attackBranch = $attackBranchMatches[
                        $attackBranchMatches.Count - 1]
                    $attackClassed = [int] $attackBranch.Groups['classed'].Value
                    $attackSpecial = [int] $attackBranch.Groups['special'].Value
                    if ($attackSpecial -ne 0) {
                        $attackTintAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            ('(?m)^battle-action-tint actor=' +
                                [string] $attackUnit +
                                ' frames=6\r?$'))).Count
                        if ($attackTintAfter -le $attackTintBefore) {
                            throw ('special attack branch did not execute ' +
                                'the six tinted action frames')
                        }
                    }
                    if ($attackClassed -ne 0) {
                        $attackClassedHoldAfter = ([regex]::Matches(
                            $attackTraceAfter,
                            ('(?m)^battle-action-classed-hold actor=' +
                                [string] $attackUnit +
                                ' ticks=8\r?$'))).Count
                        if ($attackClassedHoldAfter -le $attackClassedHoldBefore) {
                            throw ('class-dependent attack branch did not ' +
                                'execute its eight-tick hold')
                        }
                    }

                    $allAttackCardFrames = [regex]::Matches(
                        $attackTraceAfter, $attackCardFramePattern)
                    $attackCardAnimation = $null
                    for ($cardStart = 0;
                            $cardStart -le $allAttackCardFrames.Count - 5;
                            ++$cardStart) {
                        $candidateCards = @(
                            $allAttackCardFrames[
                                $cardStart..($cardStart + 4)])
                        $cardSequence = [pscustomobject] @{
                            Frames = $candidateCards
                            FinalAttack = [uint32] $candidateCards[4].
                                Groups['attack'].Value
                        }
                        $expectedFrame = 4
                        $previousAttack = [uint32]::MaxValue
                        $validCard = $true
                        foreach ($cardFrame in $candidateCards) {
                            $frameValue = [int] $cardFrame.Groups['frame'].Value
                            $attackValue = [uint32] $cardFrame.Groups['attack'].Value
                            if ($frameValue -ne $expectedFrame -or
                                    $attackValue -gt $previousAttack) {
                                $validCard = $false
                                break
                            }
                            $previousAttack = $attackValue
                            $expectedFrame = $expectedFrame - 1
                        }
                        if ($validCard -and
                                $cardSequence.FinalAttack -eq $damageAfterValue) {
                            $attackCardAnimation = $cardSequence
                        }
                    }
                    if ($null -eq $attackCardAnimation) {
                        throw ('attack did not execute a five-frame HP settlement ' +
                            'ending at {0}' -f $damageAfterValue)
                    }

                    $attackMenuDeadline = (Get-Date).AddSeconds(60)
                    do {
                        Start-Sleep -Milliseconds 100
                        $attackFinalWindows = Get-GameWindows
                        if ($attackFinalWindows -notmatch
                                'id=1287 class=Button .* visible=True') {
                            break
                        }
                    } while ((Get-Date) -lt $attackMenuDeadline)
                    if ($attackFinalWindows -match
                            'id=1287 class=Button .* visible=True') {
                        throw 'unit action menu remained open after the attack'
                    }
                    $attackFinalTrace = Get-RuntimeTraceText
                    $attackRenderAfter = ([regex]::Matches(
                        $attackFinalTrace, 'render-map-unit ')).Count
                    $attackHoverAfter = ([regex]::Matches(
                        $attackFinalTrace, 'hover-wait phase=begin')).Count
                    if ($attackRenderAfter -le $attackRenderBefore -and
                            $attackHoverAfter -le $attackHoverBefore) {
                        throw 'battle input loop did not resume after the attack'
                    }
                    Write-Output (('attack checkpoint: unit={0} {1},{2}->{3},{4} attacked unit={5} at {6},{7}; HP {8}->{9}; action-frames={10} defender-cell={11} settlement-frames={12} branch={13} special={14}') -f
                        $attackUnit, $attackStart.X, $attackStart.Y,
                        $attackDestination.X, $attackDestination.Y,
                        $attackTarget, $attackEnemyPosition.X,
                        $attackEnemyPosition.Y, $damageBeforeValue,
                        $damageAfterValue, $attackAnimation.Frames.Count,
                        $attackAnimation.SelectedCell,
                        $attackCardAnimation.Frames.Count,
                        $(if ($attackClassed -ne 0) { 'classed' } else { 'ordinary' }),
                        $attackSpecial)
                } elseif ($ExerciseMovement) {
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
                    $movementStart = $null
                    $movementDestinations = @()
                    $movementTargetBefore = 0
                    $movementActionPattern = ''
                    $movementActionEndPattern = ''
                    $movementActionBeginsBefore = 0
                    $movementActionBeginsAfter = 0
                    $movementTraceAfterClick = $movementTraceBefore

                    foreach ($friendlyUnit in @(0, 15, 16, 17, 21, 22)) {
                        if (-not $movementPositions.ContainsKey($friendlyUnit)) {
                            continue
                        }
                        $candidateStart = $movementPositions[$friendlyUnit]
                        $candidateActionPattern =
                            '(?m)^battle-unit-action begin unit=' +
                            [string] $friendlyUnit + '\r?$'
                        $candidateActionEndPattern =
                            '(?m)^battle-unit-action end unit=' +
                            [string] $friendlyUnit + ' result=\d+\r?$'
                        $candidateTargetPattern =
                            '(?m)^action-target-selection record=' +
                            [string] $friendlyUnit +
                            ' identity=\d+ initial=(?<state>\d+) ' +
                            'budget=\d+ propagated=\d+\r?$'
                        $candidateTraceBefore = Get-RuntimeTraceText
                        $candidateBeginsBefore = ([regex]::Matches(
                            $candidateTraceBefore,
                            $candidateActionPattern)).Count
                        $candidateTargetsBefore = ([regex]::Matches(
                            $candidateTraceBefore,
                            $candidateTargetPattern)).Count

                        Invoke-StoryMouseClick `
                            -X $candidateStart.X `
                            -Y $candidateStart.Y `
                            -WaitForMapCursor
                        $candidateDeadline = (Get-Date).AddSeconds(5)
                        $candidateBeginCount = $candidateBeginsBefore
                        do {
                            Start-Sleep -Milliseconds 100
                            $candidateTrace = Get-RuntimeTraceText
                            $candidateBeginCount = ([regex]::Matches(
                                $candidateTrace,
                                $candidateActionPattern)).Count
                            if ($candidateBeginCount -gt
                                    $candidateBeginsBefore) {
                                break
                            }
                        } while ((Get-Date) -lt $candidateDeadline)
                        if ($candidateBeginCount -le $candidateBeginsBefore) {
                            Invoke-StoryMouseClick `
                                -X $candidateStart.X `
                                -Y $candidateStart.Y `
                                -Synchronous `
                                -SyntheticCursor
                            $candidateDeadline = (Get-Date).AddSeconds(3)
                            do {
                                Start-Sleep -Milliseconds 100
                                $candidateTrace = Get-RuntimeTraceText
                                $candidateBeginCount = ([regex]::Matches(
                                    $candidateTrace,
                                    $candidateActionPattern)).Count
                                if ($candidateBeginCount -gt
                                        $candidateBeginsBefore) {
                                    break
                                }
                            } while ((Get-Date) -lt $candidateDeadline)
                            if ($candidateBeginCount -le
                                    $candidateBeginsBefore) {
                                continue
                            }
                        }

                        # Only native state 0xFF enters the target polling
                        # loop. States 0, 1, 5 and 6 are immediate rejection
                        # modes and may still show a modal message before the
                        # action entry returns.
                        $candidateTargetDeadline = (Get-Date).AddSeconds(5)
                        $candidateTargetMatches = [regex]::Matches(
                            $candidateTrace, $candidateTargetPattern)
                        do {
                            if ($candidateTargetMatches.Count -gt
                                    $candidateTargetsBefore) {
                                break
                            }
                            Start-Sleep -Milliseconds 100
                            $candidateTrace = Get-RuntimeTraceText
                            $candidateTargetMatches = [regex]::Matches(
                                $candidateTrace, $candidateTargetPattern)
                        } while ((Get-Date) -lt $candidateTargetDeadline)
                        if ($candidateTargetMatches.Count -le
                                $candidateTargetsBefore) {
                            continue
                        }
                        $candidateTargetMatch =
                            $candidateTargetMatches[
                                $candidateTargetMatches.Count - 1]
                        if ([int] $candidateTargetMatch.Groups['state'].Value -ne
                                0xFF) {
                            continue
                        }

                        $movementUnit = $friendlyUnit
                        $movementStart = $candidateStart
                        $movementTraceAfterClick = $candidateTrace
                        $movementActionPattern = $candidateActionPattern
                        $movementActionEndPattern = $candidateActionEndPattern
                        $movementActionBeginsBefore = $candidateBeginsBefore
                        $movementActionBeginsAfter = $candidateBeginCount
                        $movementFramePattern =
                            '(?m)^advance-unit-frame unit=' +
                            [string] $friendlyUnit +
                            ' direction=(?<direction>\d+) ' +
                            'frame=(?<frame>\d+) ' +
                            'x=(?<x>\d+) y=(?<y>\d+)\r?$'
                        $movementFramesBefore = ([regex]::Matches(
                            $movementTraceAfterClick,
                            $movementFramePattern)).Count
                        $movementTargetBefore = ([regex]::Matches(
                            $movementTraceAfterClick,
                            'selected-unit-action target-select result=1')).Count
                        $movementDestinations = @(
                            [pscustomobject] @{
                                X = $candidateStart.X
                                Y = $candidateStart.Y - 0x30
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X + 0x30
                                Y = $candidateStart.Y
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X
                                Y = $candidateStart.Y + 0x30
                            },
                            [pscustomobject] @{
                                X = $candidateStart.X - 0x30
                                Y = $candidateStart.Y
                            })
                        break
                    }
                    if ($movementUnit -eq -1) {
                        throw 'no active friendly unit accepted movement selection'
                    }
                    if ($env:CAOCAO_GATE_PAUSE_BEFORE_MOVEMENT_CLICK) {
                        $movementPauseSeconds = [int](
                            $env:CAOCAO_GATE_PAUSE_BEFORE_MOVEMENT_CLICK)
                        Write-Output (('movement pre-click pause: unit={0} ' +
                            'start={1},{2} pid={3} desktop={4} seconds={5}') -f
                            $movementUnit, $movementStart.X,
                            $movementStart.Y, $gameProcessId,
                            $desktopName, $movementPauseSeconds)
                        Write-Output (Get-GameWindows)
                        Start-Sleep -Seconds $movementPauseSeconds
                    }

                    $movementDestination = $null
                    $movementSelectionActive = $true
                    foreach ($candidateDestination in $movementDestinations) {
                        if ($candidateDestination.X -lt 0 -or
                                $candidateDestination.Y -lt 0) {
                            continue
                        }
                        if (-not $movementSelectionActive) {
                            $movementTraceBeforeReselect =
                                Get-RuntimeTraceText
                            $movementBeginsBeforeReselect = ([regex]::Matches(
                                $movementTraceBeforeReselect,
                                $movementActionPattern)).Count
                            Invoke-StoryMouseClick `
                                -X $movementStart.X `
                                -Y $movementStart.Y `
                                -WaitForMapCursor
                            $movementReselectDeadline =
                                (Get-Date).AddSeconds(8)
                            do {
                                Start-Sleep -Milliseconds 100
                                $movementTraceAfterReselect =
                                    Get-RuntimeTraceText
                                $movementBeginsAfterReselect =
                                    ([regex]::Matches(
                                        $movementTraceAfterReselect,
                                        $movementActionPattern)).Count
                                if ($movementBeginsAfterReselect -gt
                                        $movementBeginsBeforeReselect) {
                                    $movementSelectionActive = $true
                                    break
                                }
                            } while ((Get-Date) -lt
                                $movementReselectDeadline)
                            if (-not $movementSelectionActive) {
                                throw ('friendly unit could not be reselected ' +
                                    'for another movement target: unit={0}' -f
                                    $movementUnit)
                            }
                        }
                        $movementEndsBeforeClick = ([regex]::Matches(
                            (Get-RuntimeTraceText),
                            $movementActionEndPattern)).Count
                        Invoke-StoryMouseClick `
                            -X $candidateDestination.X `
                            -Y $candidateDestination.Y `
                            -WaitForMapCursor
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
                            $movementEndsAfterClick = ([regex]::Matches(
                                (Get-RuntimeTraceText),
                                $movementActionEndPattern)).Count
                            if ($movementEndsAfterClick -gt
                                    $movementEndsBeforeClick) {
                                $movementSelectionActive = $false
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
                    $allMovementFrames = [regex]::Matches(
                        $movementTraceAfter, $movementFramePattern)
                    if ($allMovementFrames.Count -le $movementFramesBefore) {
                        throw 'movement completed without rendering any native transition frames'
                    }
                    $newMovementFrames = @(
                        $allMovementFrames |
                            Select-Object -Skip $movementFramesBefore)
                    $intermediateMovementFrames = @(
                        $newMovementFrames | Where-Object {
                            [int] $_.Groups['frame'].Value -gt 0 -and
                                [int] $_.Groups['frame'].Value -lt 0x30
                        })
                    if ($newMovementFrames.Count -lt 2 -or
                            $intermediateMovementFrames.Count -eq 0) {
                        throw ('movement completed without intermediate animation: ' +
                            'rendered {0} frame(s)' -f $newMovementFrames.Count)
                    }
                    $movementFramePositions = @(
                        $newMovementFrames | ForEach-Object {
                            '{0},{1}' -f $_.Groups['x'].Value,
                                $_.Groups['y'].Value
                        } | Sort-Object -Unique)
                    if ($movementFramePositions.Count -lt 2) {
                        throw 'movement transition rendered only one screen position'
                    }
                    $lastMovementFrame = [int] (
                        $newMovementFrames[$newMovementFrames.Count - 1].
                            Groups['frame'].Value)
                    if ($lastMovementFrame -ne 0x30) {
                        throw ('movement transition ended at frame {0}, expected 48' -f
                            $lastMovementFrame)
                    }
                    Write-Output (('movement checkpoint: unit={0} {1},{2}->{3},{4} action menu opened after arrival; frames={5} intermediate={6} positions={7}') -f
                        $movementUnit, $movementStart.X, $movementStart.Y,
                        $movementDestination.X, $movementDestination.Y,
                        $newMovementFrames.Count,
                        $intermediateMovementFrames.Count,
                        $movementFramePositions.Count)

                    if ($env:CAOCAO_GATE_PAUSE_AFTER_MOVEMENT_MENU) {
                        $movementPauseSeconds = [int](
                            $env:CAOCAO_GATE_PAUSE_AFTER_MOVEMENT_MENU)
                        Write-Output (('movement post-arrival pause: unit={0} ' +
                            'destination={1},{2} pid={3} desktop={4} seconds={5}') -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y, $gameProcessId,
                            $desktopName, $movementPauseSeconds)
                        Write-Output (Get-GameWindows)
                        Start-Sleep -Seconds $movementPauseSeconds
                    }

                    if ($ExerciseMovementCancel) {
                        $cancelTraceBefore = Get-RuntimeTraceText
                        $cancelInputBefore = ([regex]::Matches(
                            $cancelTraceBefore,
                            'selected-unit-action input=255')).Count
                        $cancelRenderBefore = ([regex]::Matches(
                            $cancelTraceBefore, 'render-map-unit ')).Count
                        $cancelHoverBefore = ([regex]::Matches(
                            $cancelTraceBefore,
                            'hover-wait phase=begin')).Count

                        # Resource 0x117 contains the native IDCANCEL button
                        # (control 2). Its command path must end the modal with
                        # 0xFF, which drives selected-unit-action's restoration
                        # branch.
                        $movementCancelPosition =
                            ((10 -band 0xffff) -shl 16) -bor
                                (40 -band 0xffff)
                        $cancelLines = @(& $controlInvoker `
                            -ProcessId $gameProcessId `
                            -DesktopName $desktopName `
                            -ControlId 2 `
                            -WindowMatchControlId 1287 `
                            -LParam $movementCancelPosition `
                            -LeftClick `
                            -Post `
                            -Activate)
                        if (-not ($cancelLines |
                                Where-Object { $_ -eq 'sent' })) {
                            throw ('movement cancel action failed: ' +
                                ($cancelLines -join '; '))
                        }
                        $cancelDeadline = (Get-Date).AddSeconds(15)
                        $cancelInputObserved = $false
                        do {
                            Start-Sleep -Milliseconds 100
                            $cancelTrace = Get-RuntimeTraceText
                            $cancelInputAfter = ([regex]::Matches(
                                $cancelTrace,
                                'selected-unit-action input=255')).Count
                            $cancelWindows = Get-GameWindows
                            if ($cancelInputAfter -gt $cancelInputBefore -and
                                    $cancelWindows -notmatch
                                        'id=1287 class=Button .* visible=True') {
                                $cancelInputObserved = $true
                                break
                            }
                        } while ((Get-Date) -lt $cancelDeadline)
                        if (-not $cancelInputObserved) {
                            Write-Output $cancelWindows
                            throw ('movement cancellation did not reach the ' +
                                'native 0xFF input branch')
                        }

                        $cancelTraceAfter = Get-RuntimeTraceText
                        $restoredPositions = Get-LatestRenderedUnitPositions
                        if (-not $restoredPositions.ContainsKey($movementUnit)) {
                            throw ('cancelled unit {0} disappeared from the map' -f
                                $movementUnit)
                        }
                        $restoredPosition = $restoredPositions[$movementUnit]
                        if ($restoredPosition.X -ne $movementStart.X -or
                                $restoredPosition.Y -ne $movementStart.Y) {
                            throw ('cancelled unit {0} did not return to {1},{2}; ' +
                                'latest render was {3},{4}' -f
                                $movementUnit, $movementStart.X,
                                $movementStart.Y, $restoredPosition.X,
                                $restoredPosition.Y)
                        }
                        $cancelRenderAfter = ([regex]::Matches(
                            $cancelTraceAfter, 'render-map-unit ')).Count
                        $cancelHoverAfter = ([regex]::Matches(
                            $cancelTraceAfter,
                            'hover-wait phase=begin')).Count
                        if ($cancelRenderAfter -le $cancelRenderBefore -and
                                $cancelHoverAfter -le $cancelHoverBefore) {
                            throw 'battle input loop did not resume after movement cancellation'
                        }
                        Write-Output (('movement cancel checkpoint: unit={0} ' +
                            'destination={1},{2} restored={3},{4}') -f
                            $movementUnit, $movementDestination.X,
                            $movementDestination.Y, $movementStart.X,
                            $movementStart.Y)
                    } else {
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

    $runtimePath = if ($ExerciseSaveGame) {
        'saved slot 1 in an isolated runtime and reloaded the saved stage'
    } elseif ($ExerciseLoadGame) {
        ('loaded save slot {0} and entered the saved game state' -f
            ($LoadSlotIndex + 1))
    } elseif ($ExerciseAttack) {
        'completed the first-stage story, enemy round, friendly movement and native attack'
    } elseif ($ExerciseMovementCancel) {
        'completed the first-stage story, enemy round, friendly movement and native cancellation restoration'
    } elseif ($ExerciseMovement) {
        'completed the first-stage story, unit wait, enemy round and friendly movement'
    } elseif ($ExerciseUnitAction) {
        'completed the first-stage story boundary and native wait action'
    } elseif ($ExerciseStory) {
        'completed the first-stage story boundary'
    } elseif ($ExerciseEnvironmentDialog) {
        'applied, reopened and restored the environment settings'
    } elseif ($ExerciseApplicationMenuExtensions) {
        'exercised all five global speed commands, edited a unit-class ' +
            'attack range and restored 1x'
    } else {
        'reached the first stage'
    }
    if (-not [string]::IsNullOrWhiteSpace($EvidenceOutput)) {
        $evidencePath = [System.IO.Path]::GetFullPath($EvidenceOutput)
        $evidenceDirectory = Split-Path -Parent $evidencePath
        if (-not [string]::IsNullOrEmpty($evidenceDirectory)) {
            [void] (New-Item -ItemType Directory -Path $evidenceDirectory `
                -Force)
        }
        $gitRevision = (& git -C $root rev-parse HEAD | Out-String).Trim()
        $traceStream = [System.IO.File]::Open(
            $tracePath,
            [System.IO.FileMode]::Open,
            [System.IO.FileAccess]::Read,
            [System.IO.FileShare]::ReadWrite)
        try {
            $traceHasher = [System.Security.Cryptography.SHA256]::Create()
            try {
                $traceHashBytes = $traceHasher.ComputeHash($traceStream)
                $traceHash = -join ($traceHashBytes | ForEach-Object {
                    $_.ToString('x2')
                })
            } finally {
                $traceHasher.Dispose()
            }
        } finally {
            $traceStream.Dispose()
        }
        $traceFile = $tracePath
        $rootPrefix = $root.TrimEnd('\') + '\'
        if ($tracePath.StartsWith(
                $rootPrefix,
                [StringComparison]::OrdinalIgnoreCase)) {
            $traceFile = $tracePath.Substring($rootPrefix.Length).Replace('\', '/')
        }
        $saveEvidence = $null
        if ($ExerciseSaveGame) {
            $saveEvidence = [ordered] @{
                selectedSlot = $saveSlotIndex + 1
                isolatedDirectory = $sandboxRoot
                sourceArtifactsUnchanged = $true
            }
            $saveEvidence.artifacts = @($saveArtifactNames | ForEach-Object {
                [ordered] @{
                    name = $_
                    previousSha256 = $saveArtifactsBefore[$_].Sha256.ToLowerInvariant()
                    savedSha256 = $saveArtifactsAfter[$_].Sha256.ToLowerInvariant()
                    sourceSha256 = $sourceSaveArtifactsBefore[$_].ToLowerInvariant()
                }
            })
        }
        $hostLibraryPath = Join-Path `
            (Split-Path -Parent $executablePath) 'caocao_readable_host.dll'
        if (-not (Test-Path -LiteralPath $hostLibraryPath)) {
            throw 'readable host library is missing beside the executable'
        }
        $hostLibrarySha256 = (Get-FileHash -LiteralPath $hostLibraryPath `
            -Algorithm SHA256).Hash.ToLowerInvariant()
        $audioRequestEvidence = Get-AudioRequestEvidence `
            -TraceText (Get-RuntimeTraceText)
        $evidence = [ordered] @{
            schemaVersion = 1
            suite = 'code-only-runtime'
            result = 'pass'
            runtimeOutcome = $runtimePath
            recordedAtUtc = (Get-Date).ToUniversalTime().ToString('o')
            sourceRevision = $gitRevision
            executableSha256 = (Get-FileHash -LiteralPath $executablePath `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            hostLibrarySha256 = $hostLibrarySha256
            imageSha256 = (Get-FileHash -LiteralPath $imagePath `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            nativeExecutableSha256 = (Get-FileHash `
                -LiteralPath (Join-Path $nativeDirectoryPath 'Ekd5.exe') `
                -Algorithm SHA256).Hash.ToLowerInvariant()
            traceFile = $traceFile
            traceSha256 = $traceHash
            exercise = [ordered] @{
                story = [bool] $ExerciseStory
                storyChoice = [bool] $ExerciseStoryChoice
                unitAction = [bool] $ExerciseUnitAction
                attack = [bool] $ExerciseAttack
                movement = [bool] $ExerciseMovement
                movementCancel = [bool] $ExerciseMovementCancel
                environmentDialog = $environmentDialogExercised
                environmentStateApplied = $environmentStateApplied
                environmentStateRestored = $environmentStateRestored
                loadProgressDialog = $loadProgressDialogExercised
                loadGame = $loadGameExercised
                loadSlotIndex = $LoadSlotIndex
                saveGame = $saveGameExercised
                informationMenus = $informationMenusExercised
                applicationMenuExtensions = $applicationMenuExtensionsExercised
            }
            saveRoundTrip = $saveEvidence
            informationMenu = $informationMenuEvidence
            applicationMenuExtension = $applicationMenuExtensionEvidence
            audioRequests = $audioRequestEvidence
            storyClickLimit = $StoryClicks
            muteEnforced = $true
            nativeExecutableSectionsReadOnly = $true
            tracingStable = $true
            audioSessionAbsentOrMuted = $true
            musicHelperStarted = $false
        }
        [System.IO.File]::WriteAllText(
            $evidencePath,
            ($evidence | ConvertTo-Json -Depth 6) + [Environment]::NewLine,
            [System.Text.UTF8Encoding]::new($false))
        Write-Output "  evidence: $evidencePath"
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
