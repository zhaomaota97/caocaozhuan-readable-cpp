/* Ghidra pseudocode, not original source. Address: 0041a130 */

int __fastcall FUN_0041a130(int param_1)

{
  undefined4 local_8;
  
  for (local_8 = 0; local_8 < 4; local_8 = local_8 + 1) {
    *(undefined4 *)(param_1 + local_8 * 4) = 0;
  }
  *(undefined1 *)(param_1 + 0x10) = 0;
  return param_1;
}

