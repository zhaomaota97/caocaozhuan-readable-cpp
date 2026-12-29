Set-StrictMode -Version Latest

$script:nativeBattleTerminalPattern = (
    '(?m)^battle-phase-state event=' +
    '(?<event>state-five-return|limit-terminal|return) ' +
    'state=(?<state>[35]) limit=(?<limit>\d+) caller=(?<caller>\d+)\r?$')
$script:nativeBattlePostEncounterEventPattern = (
    '(?m)^battle-phase-state event=' +
    '(?<event>phase-return|process-begin|return) state=2 ' +
    'phase=(?<phase>\d+) limit=(?<limit>\d+) caller=(?<caller>\d+)\r?$')
$script:nativeBattlePostEncounterPattern = (
    '(?m)^battle-phase-state event=return state=2 ' +
    'phase=(?<phase>\d+) limit=(?<limit>\d+) caller=(?<caller>\d+)\r?$')
$script:nativeBattlePostActionHandoffPattern = (
    '(?m)^(?:(?:battle-phase-state event=' +
    '(?:phase-return state=2|state-five-return state=5|limit-terminal state=3) ' +
    'phase=\d+ limit=\d+ caller=\d+\r?$)|' +
    '(?:sequence-entry-count count=\d+\r?$)|' +
    '(?:campaign-event begin [^\r\n]*\r?$))')

function Get-NativeBattleTerminalPattern {
    return $script:nativeBattleTerminalPattern
}

function Get-NativeBattlePostEncounterPattern {
    return $script:nativeBattlePostEncounterPattern
}

function Get-NativeBattleTerminalEvents {
    param(
        [AllowEmptyString()]
        [string] $TraceText
    )

    if ([string]::IsNullOrEmpty($TraceText)) { return }
    foreach ($match in [regex]::Matches(
            $TraceText, $script:nativeBattleTerminalPattern)) {
        [pscustomobject] @{
            Event = $match.Groups['event'].Value
            State = [int] $match.Groups['state'].Value
            Limit = [int] $match.Groups['limit'].Value
            Caller = [int] $match.Groups['caller'].Value
            Index = $match.Index
            Length = $match.Length
            Value = $match.Value
        }
    }
}

function Get-LatestNativeBattleTerminalEvent {
    param(
        [AllowEmptyString()]
        [string] $TraceText
    )

    $events = @(Get-NativeBattleTerminalEvents -TraceText $TraceText)
    if ($events.Count -eq 0) { return $null }
    return $events[$events.Count - 1]
}

function Get-NativeBattlePostEncounterEvents {
    param(
        [AllowEmptyString()]
        [string] $TraceText
    )

    if ([string]::IsNullOrEmpty($TraceText)) { return }
    foreach ($match in [regex]::Matches(
            $TraceText, $script:nativeBattlePostEncounterEventPattern)) {
        [pscustomobject] @{
            Event = $match.Groups['event'].Value
            State = 2
            Phase = [int] $match.Groups['phase'].Value
            Limit = [int] $match.Groups['limit'].Value
            Caller = [int] $match.Groups['caller'].Value
            Index = $match.Index
            Length = $match.Length
            Value = $match.Value
        }
    }
}

function Get-NativeBattlePostEncounterCompletions {
    param(
        [AllowEmptyString()]
        [string] $TraceText
    )

    $events = @(Get-NativeBattlePostEncounterEvents -TraceText $TraceText)
    for ($index = 0; $index + 2 -lt $events.Count; ++$index) {
        $phaseReturn = $events[$index]
        $processBegin = $events[$index + 1]
        $returnEvent = $events[$index + 2]
        if ($phaseReturn.Event -ne 'phase-return' -or
                $processBegin.Event -ne 'process-begin' -or
                $returnEvent.Event -ne 'return') {
            continue
        }
        if ($processBegin.Phase -ne ($phaseReturn.Phase + 1) -or
                $returnEvent.Phase -ne $processBegin.Phase -or
                $processBegin.Limit -ne $phaseReturn.Limit -or
                $returnEvent.Limit -ne $phaseReturn.Limit -or
                $processBegin.Caller -ne 0 -or
                $returnEvent.Caller -ne 0) {
            continue
        }
        [pscustomobject] @{
            Event = 'return'
            State = 2
            Phase = $returnEvent.Phase
            StartPhase = $phaseReturn.Phase
            Limit = $returnEvent.Limit
            Caller = $returnEvent.Caller
            Index = $returnEvent.Index
            Length = $returnEvent.Length
            Value = $returnEvent.Value
            ReturnEvent = $returnEvent
            Events = @($phaseReturn, $processBegin, $returnEvent)
        }
    }
}

function Test-NativeBattlePostActionHandoff {
    param(
        [AllowEmptyString()]
        [string] $TraceText,
        [ValidateRange(0, [int]::MaxValue)]
        [int] $AfterOffset = 0
    )

    if ([string]::IsNullOrEmpty($TraceText) -or
            $AfterOffset -ge $TraceText.Length) {
        return $false
    }
    return [regex]::IsMatch(
        $TraceText.Substring($AfterOffset),
        $script:nativeBattlePostActionHandoffPattern)
}

function Test-NativeBattleVictoryEvent {
    param([AllowNull()] $Event)

    return $null -ne $Event -and
        [int] $Event.State -eq 5 -and
        [string] $Event.Event -eq 'state-five-return'
}

Export-ModuleMember -Function @(
    'Get-NativeBattleTerminalPattern',
    'Get-NativeBattlePostEncounterPattern',
    'Get-NativeBattleTerminalEvents',
    'Get-LatestNativeBattleTerminalEvent',
    'Get-NativeBattlePostEncounterEvents',
    'Get-NativeBattlePostEncounterCompletions',
    'Test-NativeBattlePostActionHandoff',
    'Test-NativeBattleVictoryEvent')
