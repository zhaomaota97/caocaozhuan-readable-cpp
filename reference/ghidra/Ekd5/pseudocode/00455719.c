/* Ghidra pseudocode, not original source. Address: 00455719 */

void __fastcall FUN_00455719(int param_1)

{
  *(undefined4 *)(param_1 + 0x48) = *(undefined4 *)(param_1 + 4);
  *(undefined4 *)(param_1 + 0x4c) = *(undefined4 *)(param_1 + 8);
  return;
}

