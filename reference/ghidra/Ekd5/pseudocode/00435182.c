/* Ghidra pseudocode, not original source. Address: 00435182 */

undefined4 __cdecl FUN_00435182(byte param_1)

{
  undefined4 local_c;
  
  if ((param_1 < 0x12) || (0x16 < param_1)) {
    local_c = 0;
  }
  else {
    local_c = 1;
  }
  return local_c;
}

