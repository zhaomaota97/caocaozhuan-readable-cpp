/* Ghidra pseudocode, not original source. Address: 0047da09 */

void __cdecl FUN_0047da09(int *param_1)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  int iVar7;
  int local_8;
  
  piVar4 = param_1;
  iVar7 = param_1[2];
  iVar1 = *param_1;
  local_8 = iVar7 - iVar1;
  if (local_8 < 0) {
    local_8 = -local_8;
  }
  iVar2 = param_1[3];
  iVar3 = param_1[1];
  iVar5 = iVar2 - iVar3;
  if (iVar5 < 0) {
    iVar5 = -iVar5;
  }
  if (iVar5 < local_8) {
    iVar6 = ((iVar2 <= iVar3) - 1 & 2) - 1;
    if (iVar7 < iVar1) {
      *param_1 = iVar7;
      param_1[2] = iVar1;
      param_1[1] = iVar2;
      param_1[3] = iVar3;
      iVar6 = -iVar6;
    }
    FUN_0047db25(*param_1,param_1[1],DAT_004b78e8);
    param_1 = (int *)0x1;
    iVar7 = local_8 >> 1;
    while( true ) {
      *piVar4 = *piVar4 + 1;
      if (piVar4[2] < *piVar4) break;
      iVar7 = iVar7 - iVar5;
      if (iVar7 < 0) {
        iVar7 = iVar7 + local_8;
        piVar4[1] = piVar4[1] + iVar6;
      }
      FUN_0047db25(*piVar4,piVar4[1],(&DAT_004b78e8)[(uint)param_1 & 0xf]);
      param_1 = (int *)((int)param_1 + 1);
    }
  }
  else {
    iVar6 = ((iVar7 <= iVar1) - 1 & 2) - 1;
    if (iVar2 < iVar3) {
      param_1[1] = iVar2;
      param_1[3] = iVar3;
      *param_1 = iVar7;
      param_1[2] = iVar1;
      iVar6 = -iVar6;
    }
    FUN_0047db25(*param_1,param_1[1],DAT_004b78e8);
    param_1 = (int *)0x1;
    iVar7 = iVar5 >> 1;
    while( true ) {
      piVar4[1] = piVar4[1] + 1;
      if (piVar4[3] < piVar4[1]) break;
      iVar7 = iVar7 - local_8;
      if (iVar7 < 0) {
        iVar7 = iVar7 + iVar5;
        *piVar4 = *piVar4 + iVar6;
      }
      FUN_0047db25(*piVar4,piVar4[1],(&DAT_004b78e8)[(uint)param_1 & 0xf]);
      param_1 = (int *)((int)param_1 + 1);
    }
  }
  return;
}

