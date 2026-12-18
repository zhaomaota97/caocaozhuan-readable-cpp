/* Ghidra pseudocode, not original source. Address: 004077d0 */

uint __fastcall FUN_004077d0(int param_1)

{
  uint uVar1;
  
  if (*(byte *)(param_1 + 0x2b) < 0x27) {
    uVar1 = *(byte *)(param_1 + 0x2b) / 3;
  }
  else if (*(byte *)(param_1 + 0x2b) < 0x35) {
    uVar1 = *(byte *)(param_1 + 0x2b) - 0x1a;
  }
  else {
    uVar1 = 0x1b;
  }
  return uVar1;
}

