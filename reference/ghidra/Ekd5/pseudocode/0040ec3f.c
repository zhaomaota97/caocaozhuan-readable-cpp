/* Ghidra pseudocode, not original source. Address: 0040ec3f */

void __fastcall FUN_0040ec3f(int param_1)

{
  *(undefined4 *)(param_1 + 4) = *(undefined4 *)(param_1 + 0x1c);
  if (*(int *)(param_1 + 8) + (uint)*(byte *)(param_1 + 0x24) <= *(uint *)(param_1 + 0x18)) {
    *(uint *)(param_1 + 8) = *(int *)(param_1 + 8) + (uint)*(byte *)(param_1 + 0x24);
  }
  return;
}

