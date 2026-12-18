/* Ghidra pseudocode, not original source. Address: 00439576 */

undefined4 __cdecl FUN_00439576(byte param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 0x27) {
    uVar1 = 0;
  }
  else if ((param_1 < 0x40) || (0x43 < param_1)) {
    uVar1 = 1;
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

