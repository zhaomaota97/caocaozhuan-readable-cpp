/* Ghidra pseudocode, not original source. Address: 0046dde0 */

void __fastcall FUN_0046dde0(int param_1)

{
  if (*(int *)(param_1 + 0x3c) == 0) {
    FUN_0040c7a9(&DAT_004a1140 + *(int *)(param_1 + 0x44) * 0x19,0);
    FUN_0045f710(&DAT_004a1140 + *(int *)(param_1 + 0x44) * 0x19);
    FUN_0046dcbb(param_1,&DAT_00486d88);
  }
  else {
    FUN_0040e070((int)(&DAT_004a1140 + *(int *)(param_1 + 0x44) * 0x19));
    FUN_0045f710(&DAT_004a1140 + *(int *)(param_1 + 0x44) * 0x19);
    FUN_0046dcbb(param_1,&DAT_00486d68);
  }
  return;
}

