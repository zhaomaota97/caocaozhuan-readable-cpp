/* Ghidra pseudocode, not original source. Address: 0041b666 */

void FUN_0041b666(void)

{
  int iVar1;
  uint local_c;
  undefined1 *local_8;
  
  iVar1 = FUN_0041b51e((uint *)s_DATA_E5_0048bb60,0,DAT_00496f60);
  if (iVar1 != 0) {
    local_8 = DAT_00496f60;
    for (local_c = 0; local_c < 0x200; local_c = local_c + 1) {
      local_8 = FUN_00408be3(&DAT_004a1b68 + local_c * 0x48,(ushort)local_c,local_8,0);
    }
  }
  return;
}

