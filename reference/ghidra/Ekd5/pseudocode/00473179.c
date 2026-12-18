/* Ghidra pseudocode, not original source. Address: 00473179 */

void __fastcall FUN_00473179(int param_1)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 6; local_8 = local_8 + 1) {
    *(undefined4 *)(param_1 + local_8 * 4) = 0;
    *(undefined4 *)(param_1 + 0x18 + local_8 * 4) = 0;
    *(undefined4 *)(param_1 + 0x30 + local_8 * 4) = 0;
    *(undefined4 *)(param_1 + 0x48 + local_8 * 4) = 0;
    *(undefined4 *)(param_1 + 0x60 + local_8 * 4) = 0;
  }
  *(undefined1 *)(param_1 + 0x78) = 0;
  return;
}

