/* Ghidra pseudocode, not original source. Address: 00479694 */

uint __cdecl FUN_00479694(int param_1)

{
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (0x1ff < local_8) {
      return 0xffff;
    }
    if (*(int *)(&DAT_004b6cf0 + local_8 * 4) == param_1) break;
    local_8 = local_8 + 1;
  }
  return local_8;
}

