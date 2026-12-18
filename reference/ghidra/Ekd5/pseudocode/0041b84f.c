/* Ghidra pseudocode, not original source. Address: 0041b84f */

void FUN_0041b84f(void)

{
  int iVar1;
  uint local_c;
  undefined1 *local_8;
  
  iVar1 = FUN_0041b51e((uint *)s_DATA_E5_0048bb60,5,DAT_00496f60);
  if (iVar1 != 0) {
    local_8 = DAT_00496f60;
    for (local_c = 0; local_c < 0x44; local_c = local_c + 1) {
      local_8 = FUN_0040ddaf(&DAT_004af4c0 + local_c * 0x46,local_8);
    }
  }
  return;
}

