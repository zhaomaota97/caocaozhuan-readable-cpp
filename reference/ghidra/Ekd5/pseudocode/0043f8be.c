/* Ghidra pseudocode, not original source. Address: 0043f8be */

void __fastcall FUN_0043f8be(int *param_1,undefined4 param_2)

{
  byte bVar1;
  int iVar2;
  undefined4 extraout_EDX;
  
  iVar2 = FUN_00407a09(&DAT_004a1b68 + *param_1 * 0x48,param_2,'*');
  if (iVar2 == 0) {
    bVar1 = FUN_0041df70(param_1);
    FUN_0044f9a0((int)(&DAT_004abfa0 + (uint)bVar1 * 0x1b));
  }
  else {
    FUN_00407af2(&DAT_004a1b68 + *param_1 * 0x48,extraout_EDX,'*');
  }
  return;
}

