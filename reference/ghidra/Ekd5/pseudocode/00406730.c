/* Ghidra pseudocode, not original source. Address: 00406730 */

void __fastcall FUN_00406730(int param_1)

{
  *(byte *)(param_1 + 5) = *(char *)(param_1 + 5) + 1U & 7;
  return;
}

