/* Ghidra pseudocode, not original source. Address: 00427f2e */

byte * __cdecl FUN_00427f2e(byte *param_1)

{
  uint local_8;
  
  FUN_00427f04(param_1,(ushort *)&local_8);
  return param_1 + (local_8 & 0xffff);
}

