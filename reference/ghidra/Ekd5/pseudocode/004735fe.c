/* Ghidra pseudocode, not original source. Address: 004735fe */

void __fastcall FUN_004735fe(int param_1)

{
  if (*(char *)(param_1 + 0x78) != '\0') {
    *(char *)(param_1 + 0x78) = *(char *)(param_1 + 0x78) + -1;
  }
  return;
}

