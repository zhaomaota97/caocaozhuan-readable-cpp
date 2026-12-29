$ErrorActionPreference = 'Stop'

Import-Module (Join-Path $PSScriptRoot 'runtime-trace-evidence.psm1') -Force

$postBattleEvent = @'
battle-phase-state event=phase-return state=2 phase=9 limit=20 caller=0
battle-phase-state event=process-begin state=2 phase=10 limit=20 caller=0
battle-phase-state event=return state=2 phase=10 limit=20 caller=0
'@
if (@(Get-NativeBattleTerminalEvents -TraceText $postBattleEvent).Count -ne 0) {
    throw 'state-two post-battle processing was misclassified as a battle terminal'
}
$postEncounter = @(
    Get-NativeBattlePostEncounterEvents -TraceText $postBattleEvent)
if ($postEncounter.Count -ne 2 -or
        $postEncounter[0].Phase -ne 9 -or
        $postEncounter[1].Phase -ne 10) {
    throw 'state-two post-encounter boundary was not recognized exactly'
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
