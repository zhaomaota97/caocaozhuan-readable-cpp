/* Ghidra pseudocode, not original source. Address: 00474290 */

int __fastcall FUN_00474290(int param_1)

{
  return (uint)((*(int *)(param_1 + 8) + -0x30) * *(int *)(param_1 + 0x14)) /
         (uint)(*(int *)(param_1 + 0x10) - *(int *)(param_1 + 0xc)) + 0x10;
}

