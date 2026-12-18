/* Ghidra pseudocode, not original source. Address: 0040fb50 */

undefined4 __fastcall FUN_0040fb50(int param_1)

{
  return *(undefined4 *)
          (*(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x30) + *(int *)(param_1 + 4) * 4);
}

