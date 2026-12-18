/* Ghidra pseudocode, not original source. Address: 0043d0b1 */

undefined4 __cdecl FUN_0043d0b1(undefined1 param_1)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0x12:
    uVar1 = 0x19;
    break;
  case 0x13:
  case 0x14:
  case 0x16:
    uVar1 = 0x14;
    break;
  case 0x15:
    uVar1 = 0xf;
    break;
  default:
    uVar1 = 0;
  }
  return uVar1;
}

