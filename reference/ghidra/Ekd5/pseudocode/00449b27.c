/* Ghidra pseudocode, not original source. Address: 00449b27 */

undefined4 __cdecl FUN_00449b27(undefined1 param_1)

{
  undefined4 uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = 0x20;
    break;
  case 1:
    uVar1 = 8;
    break;
  case 2:
    uVar1 = 0x40;
    break;
  case 3:
    uVar1 = 0x10;
    break;
  default:
    uVar1 = 0x40;
  }
  return uVar1;
}

