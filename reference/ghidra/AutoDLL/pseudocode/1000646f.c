/* Ghidra pseudocode, not original source. Address: 1000646f */


uint __fastcall FUN_1000646f(int param_1)

{
  if (*(int *)(param_1 + 0x404) == 0) {
    return 0x100;
  }
  return *(uint *)(param_1 + 0x400) >> 2;
}

