/* Ghidra pseudocode, not original source. Address: 00464fef */

void __fastcall FUN_00464fef(int param_1)

{
  *(undefined4 *)(param_1 + 0xc) = 0;
  *(undefined4 *)(param_1 + 0x10) = 0;
  *(undefined1 *)(param_1 + 0x14) = 0;
  if (*(int *)(param_1 + 0x18) != 0) {
    FUN_00481020(*(undefined **)(param_1 + 0x18));
  }
  *(undefined4 *)(param_1 + 0x18) = 0;
  *(undefined4 *)(param_1 + 0x1c) = 0xffffffff;
  *(undefined4 *)(param_1 + 0x20) = 0;
  return;
}

