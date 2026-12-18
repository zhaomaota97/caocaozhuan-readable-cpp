/* Ghidra pseudocode, not original source. Address: 0041b6cf */

void FUN_0041b6cf(void)

{
  int iVar1;
  uint local_c;
  undefined1 *local_8;
  
  iVar1 = FUN_0041b51e((uint *)s_DATA_E5_0048bb60,1,DAT_00496f60);
  if (iVar1 != 0) {
    local_8 = DAT_00496f60;
    for (local_c = 0; local_c < 0x68; local_c = local_c + 1) {
      local_8 = FUN_0040c537(&DAT_004a1140 + local_c * 0x19,local_8);
    }
  }
  return;
}

