/* Ghidra pseudocode, not original source. Address: 00407818 */

undefined1 __fastcall FUN_00407818(void *param_1)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined1 local_8;
  
  local_8 = 0;
  bVar1 = FUN_00406610((int)param_1);
  if (0xf < bVar1) {
    if (bVar1 < 0x12) {
      return 1;
    }
    if (bVar1 == 0x2b) {
      return 4;
    }
  }
  iVar2 = FUN_00407a09(param_1,extraout_EDX,'+');
  if (iVar2 != 0) {
    local_8 = FUN_00407af2(param_1,extraout_EDX_00,'+');
  }
  return local_8;
}

