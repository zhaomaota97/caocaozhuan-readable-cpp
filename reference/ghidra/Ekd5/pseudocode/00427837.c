/* Ghidra pseudocode, not original source. Address: 00427837 */

short __cdecl FUN_00427837(uint param_1)

{
  undefined2 local_8;
  
  local_8 = (short)((int)(param_1 & 0xffff) >> 3);
  if ((param_1 & 7) != 0) {
    local_8 = local_8 + 1;
  }
  return local_8;
}

