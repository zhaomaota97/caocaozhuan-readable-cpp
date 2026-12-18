/* Ghidra pseudocode, not original source. Address: 004028a6 */

undefined4 __fastcall FUN_004028a6(int *param_1)

{
  uint uVar1;
  undefined4 uVar2;
  undefined4 uVar3;
  uint uVar4;
  int local_10;
  
  uVar1 = FUN_004036c0((int)param_1);
  FUN_0041921f(param_1 + 2,(uint)*(byte *)(param_1 + 7) * 0x14 + 0x14,0);
  for (local_10 = 0; local_10 < (int)(uint)*(byte *)((int)param_1 + 0x1d); local_10 = local_10 + 1)
  {
    if (*param_1 != 1) {
      return 0;
    }
    uVar2 = FUN_00480ff0(0);
    uVar3 = FUN_00480fe0(uVar1);
    *(undefined4 *)(param_1[3] + local_10 * 4) = uVar3;
    FUN_00480ff0(uVar2);
    if (*(int *)(param_1[3] + local_10 * 4) == 0) {
      return 0;
    }
    uVar4 = FUN_00419167(param_1 + 2,*(LPVOID *)(param_1[3] + local_10 * 4),uVar1);
    if (uVar1 != uVar4) {
      return 0;
    }
  }
  local_10 = 0;
  while( true ) {
    if ((int)(uint)*(byte *)((int)param_1 + 0x1e) <= local_10) {
      return 1;
    }
    if (*param_1 != 1) {
      return 0;
    }
    uVar2 = FUN_00480ff0(0);
    uVar3 = FUN_00480fe0(uVar1);
    *(undefined4 *)(param_1[3] + 0xa0 + local_10 * 4) = uVar3;
    FUN_00480ff0(uVar2);
    if (*(int *)(param_1[3] + 0xa0 + local_10 * 4) == 0) {
      return 0;
    }
    uVar4 = FUN_00419167(param_1 + 2,*(LPVOID *)(param_1[3] + 0xa0 + local_10 * 4),uVar1);
    if (uVar1 != uVar4) break;
    local_10 = local_10 + 1;
  }
  return 0;
}

