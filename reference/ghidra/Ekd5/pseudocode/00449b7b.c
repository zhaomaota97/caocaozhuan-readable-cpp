/* Ghidra pseudocode, not original source. Address: 00449b7b */

undefined4 __cdecl FUN_00449b7b(uint param_1)

{
  undefined4 uVar1;
  
  if ((param_1 & 1) == 0) {
    if ((param_1 & 2) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 1;
    }
  }
  else if ((param_1 & 2) == 0) {
    uVar1 = 2;
  }
  else {
    uVar1 = 3;
  }
  return uVar1;
}

