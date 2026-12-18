/* Ghidra pseudocode, not original source. Address: 0045d7f4 */

void __fastcall FUN_0045d7f4(int param_1)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 0x1e; local_8 = local_8 + 1) {
    *(undefined4 *)(param_1 + 0x8c + local_8 * 4) = 0;
  }
  for (local_8 = 0; local_8 < 0xf; local_8 = local_8 + 1) {
    *(undefined1 *)(param_1 + local_8 + 0x28) = 0xff;
  }
  *(undefined4 *)(param_1 + 0x108) = 0;
  return;
}

