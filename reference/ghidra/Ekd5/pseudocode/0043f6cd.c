/* Ghidra pseudocode, not original source. Address: 0043f6cd */

void __fastcall FUN_0043f6cd(int *param_1,undefined4 param_2,uint param_3)

{
  uint uVar1;
  
  uVar1 = FUN_0040721b(&DAT_004a1b68 + *param_1 * 0x48,param_2);
  if (uVar1 < param_3) {
    param_1[4] = uVar1;
  }
  else {
    param_1[4] = param_3;
  }
  return;
}

