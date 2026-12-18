/* Ghidra pseudocode, not original source. Address: 004768c0 */

int FUN_004768c0(void)

{
  bool bVar1;
  undefined3 extraout_var;
  uint local_c;
  int local_8;
  
  local_8 = 0;
  _memset(&DAT_004b6cf0,0xffff,0x800);
  for (local_c = 0; local_c < 0xae; local_c = local_c + 1) {
    bVar1 = FUN_0041a190(local_c);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      *(uint *)(&DAT_004b6cf0 + local_8 * 4) = local_c;
      local_8 = local_8 + 1;
    }
  }
  return local_8;
}

