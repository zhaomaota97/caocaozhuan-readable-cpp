/* Ghidra pseudocode, not original source. Address: 004268cc */

undefined * __cdecl FUN_004268cc(uint param_1)

{
  undefined *local_8;
  
  local_8 = &DAT_004a1100;
  if ((param_1 & 0xf000) == 0x1000) {
    local_8 = FUN_0040be60(param_1 & 0xfff);
  }
  return local_8;
}

