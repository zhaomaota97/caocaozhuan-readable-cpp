/* Ghidra pseudocode, not original source. Address: 0040fcb1 */

undefined1 __fastcall FUN_0040fcb1(int param_1)

{
  undefined1 uVar1;
  
  *(int *)(param_1 + 8) = *(int *)(param_1 + 8) + 1;
  uVar1 = **(undefined1 **)(param_1 + 0xc);
  *(int *)(param_1 + 0xc) = *(int *)(param_1 + 0xc) + 1;
  return uVar1;
}

