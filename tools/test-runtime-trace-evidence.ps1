$ErrorActionPreference = 'Stop'

Import-Module (Join-Path $PSScriptRoot 'runtime-trace-evidence.psm1') -Force

$postBattleEvent = @'
battle-phase-state event=phase-return state=2 phase=8 limit=20 caller=0
battle-phase-state event=process-begin state=2 phase=9 limit=20 caller=0
battle-phase-state event=return state=2 phase=9 limit=20 caller=0
'@
if (@(Get-NativeBattleTerminalEvents -TraceText $postBattleEvent).Count -ne 0) {
    throw 'state-two post-battle processing was misclassified as a battle terminal'
}
$postEncounter = @(
    Get-NativeBattlePostEncounterEvents -TraceText $postBattleEvent)
if ($postEncounter.Count -ne 3 -or
        $postEncounter[0].Phase -ne 8 -or
        $postEncounter[1].Phase -ne 9 -or
        $postEncounter[2].Event -ne 'return' -or
        $postEncounter[2].Phase -ne 9) {
    throw 'state-two post-encounter boundary was not recognized exactly'
}
$postEncounterCompletions = @(
    Get-NativeBattlePostEncounterCompletions -TraceText $postBattleEvent)
if ($postEncounterCompletions.Count -ne 1 -or
        $postEncounterCompletions[0].StartPhase -ne 8 -or
        $postEncounterCompletions[0].Phase -ne 9 -or
        $postEncounterCompletions[0].Event -ne 'return') {
    throw 'complete state-two post-encounter sequence was not recognized'
}
$postEncounterPattern = Get-NativeBattlePostEncounterPattern
if ([regex]::Matches($postBattleEvent, $postEncounterPattern).Count -ne 1) {
    throw 'post-encounter return marker was not counted exactly once'
}

$incompletePostBattleEvent = @'
battle-phase-state event=phase-return state=2 phase=8 limit=20 caller=0
battle-phase-state event=process-begin state=2 phase=9 limit=20 caller=0
'@
if (@(Get-NativeBattlePostEncounterCompletions `
            -TraceText $incompletePostBattleEvent).Count -ne 0) {
    throw 'incomplete state-two processing was accepted as a completion'
}
if ([regex]::Matches(
        $incompletePostBattleEvent, $postEncounterPattern).Count -ne 0) {
    throw 'incomplete state-two processing emitted a return marker'
}

$mismatchedPostBattleEvent = @'
battle-phase-state event=phase-return state=2 phase=8 limit=20 caller=0
battle-phase-state event=process-begin state=2 phase=9 limit=20 caller=0
battle-phase-state event=return state=2 phase=10 limit=20 caller=0
'@
if (@(Get-NativeBattlePostEncounterCompletions `
            -TraceText $mismatchedPostBattleEvent).Count -ne 0) {
    throw 'mismatched state-two processing was accepted as a completion'
}
if ([regex]::Matches(
        $mismatchedPostBattleEvent, $postEncounterPattern).Count -ne 1) {
    throw 'mismatched fixture did not exercise the return-marker gate'
}

$victoryEvent = @'
battle-phase-state event=state-five-return state=5 limit=20 caller=0
'@
$victory = Get-LatestNativeBattleTerminalEvent -TraceText $victoryEvent
if (-not (Test-NativeBattleVictoryEvent -Event $victory)) {
    throw 'state-five-return was not accepted as native victory'
}

$limitEvent = @'
battle-phase-state event=limit-terminal state=3 limit=20 caller=0
'@
$limit = Get-LatestNativeBattleTerminalEvent -TraceText $limitEvent
if ($null -eq $limit -or (Test-NativeBattleVictoryEvent -Event $limit)) {
    throw 'round-limit terminal was misclassified as native victory'
}

Write-Output 'PASS: native battle terminal evidence classification'
