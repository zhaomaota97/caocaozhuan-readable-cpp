/* Ghidra pseudocode, not original source. Address: 0043f70e */

void __fastcall FUN_0043f70e(int *param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = FUN_0040724a(&DAT_004a1b68 + *param_1 * 0x48,param_2);
  if (uVar1 < param_3) {
    param_1[5] = uVar1;
  }
  else {
    param_1[5] = param_3;
  }
  return;
}

