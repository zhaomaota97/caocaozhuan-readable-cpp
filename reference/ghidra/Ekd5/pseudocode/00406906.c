/* Ghidra pseudocode, not original source. Address: 00406906 */

uint __cdecl FUN_00406906(byte param_1)

{
  uint uVar1;
  
  if (param_1 < 0x27) {
    uVar1 = param_1 / 3;
  }
  else if (param_1 < 0x35) {
    uVar1 = param_1 - 0x1a;
  }
  else {
    uVar1 = 0x1b;
  }
  return uVar1;
}

