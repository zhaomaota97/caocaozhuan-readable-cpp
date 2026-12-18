/* Ghidra pseudocode, not original source. Address: 0040beb8 */

undefined4 __cdecl FUN_0040beb8(uint param_1)

{
  undefined4 uVar1;
  
  if (param_1 < 0x68) {
    uVar1 = FUN_0045f710(&DAT_004a1140 + param_1 * 0x19);
  }
  else {
    uVar1 = 0;
  }
  return uVar1;
}

