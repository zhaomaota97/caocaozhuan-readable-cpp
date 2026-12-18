/* Ghidra pseudocode, not original source. Address: 0040fc87 */

uint __fastcall FUN_0040fc87(int param_1)

{
  return (uint)(*(int *)(*(int *)(param_1 + 0x20) + *(int *)(param_1 + 0x30)) -
               *(int *)(param_1 + 0x30)) >> 2;
}

