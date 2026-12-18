/* Ghidra pseudocode, not original source. Address: 0043e515 */

undefined4 __cdecl FUN_0043e515(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  
  uVar1 = FUN_0043e320((int)(&DAT_004b2c50 + param_1 * 0x24));
  switch(uVar1) {
  case 0:
    uVar2 = 1;
    break;
  case 1:
  case 3:
    uVar2 = 2;
    break;
  case 2:
    uVar2 = 0;
    break;
  default:
    uVar2 = 0;
  }
  return uVar2;
}

