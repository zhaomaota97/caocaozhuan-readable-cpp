/* Ghidra pseudocode, not original source. Address: 0040d9ee */

undefined4 __fastcall FUN_0040d9ee(int param_1)

{
  byte bVar1;
  
  bVar1 = 0;
  while( true ) {
    if (0x10 < bVar1) {
      return 0;
    }
    if (*(char *)(param_1 + 0x26b + (uint)bVar1) != '\0') break;
    bVar1 = bVar1 + 1;
  }
  return 1;
}

