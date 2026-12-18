/* Ghidra pseudocode, not original source. Address: 00474b0f */

bool __cdecl FUN_00474b0f(HWND param_1,undefined4 param_2,undefined *param_3,undefined4 param_4)

{
  int iVar1;
  undefined4 local_1c [6];
  
  if (param_3 == (undefined *)0x0) {
    param_3 = &DAT_0048e848;
  }
  FUN_00475600(local_1c);
  iVar1 = FUN_0046f982(local_1c,param_1,param_2,param_3,0x154,param_4);
  return iVar1 == 6;
}

