/* Ghidra pseudocode, not original source. Address: 00449ae8 */

undefined4 __cdecl FUN_00449ae8(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 & 8) == 0) {
    if ((param_1 & 0x10) == 0) {
      if ((param_1 & 0x20) == 0) {
        if ((param_1 & 0x40) == 0) {
          uVar1 = 2;
        }
        else {
          uVar1 = 2;
        }
      }
      else {
        uVar1 = 0;
      }
    }
    else {
      uVar1 = 3;
    }
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

