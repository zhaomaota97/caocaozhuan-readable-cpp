/* Ghidra pseudocode, not original source. Address: 00453ea8 */

void __fastcall FUN_00453ea8(int param_1)

{
  undefined4 uVar1;
  
  FUN_00425bc2(&DAT_00497fb0);
  uVar1 = FUN_00425c26(0x497fb0);
  *(undefined4 *)(param_1 + 0x1b70) = uVar1;
  uVar1 = FUN_00425c37(0x497fb0);
  *(undefined4 *)(param_1 + 0x1b74) = uVar1;
  return;
}

