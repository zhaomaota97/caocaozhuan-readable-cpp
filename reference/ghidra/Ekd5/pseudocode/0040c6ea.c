/* Ghidra pseudocode, not original source. Address: 0040c6ea */

uint __fastcall FUN_0040c6ea(uint param_1)

{
  uint uVar1;
  
  if (*(byte *)(param_1 + 0x11) < 0xe) {
    uVar1 = param_1 & 0xffffff00;
  }
  else if (*(byte *)(param_1 + 0x11) < 0x12) {
    uVar1 = 1;
  }
  else if (*(byte *)(param_1 + 0x11) < 0x3f) {
    uVar1 = 2;
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

