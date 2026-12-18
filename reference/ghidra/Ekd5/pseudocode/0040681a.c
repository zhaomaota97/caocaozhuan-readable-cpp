/* Ghidra pseudocode, not original source. Address: 0040681a */

undefined4 __cdecl FUN_0040681a(int param_1)

{
  byte bVar1;
  undefined4 uVar2;
  
  bVar1 = FUN_00409540((int)(&DAT_004a1140 + param_1 * 0x19));
  if ((bVar1 < 10) || (bVar1 == 0x18)) {
    uVar2 = 0;
  }
  else if ((bVar1 < 0xe) || (bVar1 == 0x19)) {
    uVar2 = 2;
  }
  else if ((bVar1 < 0x12) || (bVar1 == 0x1a)) {
    uVar2 = 1;
  }
  else if (bVar1 == 0x1b) {
    uVar2 = 3;
  }
  else if (bVar1 == 0x1c) {
    uVar2 = 4;
  }
  else if (bVar1 == 0x1d) {
    uVar2 = 5;
  }
  else if (bVar1 == 0x1e) {
    uVar2 = 6;
  }
  else if (bVar1 == 0x20) {
    uVar2 = 7;
  }
  else if (bVar1 == 0x1f) {
    uVar2 = 8;
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}

