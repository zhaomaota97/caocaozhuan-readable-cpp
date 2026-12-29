Set-StrictMode -Version Latest

$script:nativeBattleTerminalPattern = (
    '(?m)^battle-phase-state event=' +
    '(?<event>state-five-return|limit-terminal|return) ' +
    'state=(?<state>[35]) limit=(?<limit>\d+) caller=(?<caller>\d+)\r?$')
$script:nativeBattlePostEncounterPattern = (
    '(?m)^battle-phase-state event=' +
    '(?<event>phase-return|process-begin) state=2 ' +
    'phase=(?<phase>9|10) limit=(?<limit>\d+) caller=(?<caller>\d+)\r?$')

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
            $TraceText, $script:nativeBattlePostEncounterPattern)) {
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
    'Test-NativeBattleVictoryEvent')
