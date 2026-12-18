/* Ghidra pseudocode, not original source. Address: 0040fb78 */

void __fastcall FUN_0040fb78(int param_1)

{
  int iVar1;
  
  iVar1 = FUN_0040fb50(param_1);
  *(undefined4 *)(param_1 + 8) = 0;
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0x20) + iVar1;
  return;
}

