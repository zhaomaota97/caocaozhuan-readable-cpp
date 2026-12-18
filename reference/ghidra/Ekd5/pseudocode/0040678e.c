/* Ghidra pseudocode, not original source. Address: 0040678e */

undefined4 __cdecl FUN_0040678e(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_00409520((int)(&DAT_004a1140 + param_1 * 0x19));
  switch(uVar1) {
  case 0x18:
    uVar2 = 0;
    break;
  case 0x19:
    uVar2 = 2;
    break;
  case 0x1a:
    uVar2 = 1;
    break;
  case 0x1b:
    uVar2 = 3;
    break;
  case 0x1c:
    uVar2 = 4;
    break;
  case 0x1d:
    uVar2 = 5;
    break;
  case 0x1e:
    uVar2 = 6;
    break;
  case 0x1f:
    uVar2 = 8;
    break;
  case 0x20:
    uVar2 = 7;
    break;
  default:
    uVar2 = 0xff;
  }
  return uVar2;
}

