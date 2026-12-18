/* Ghidra pseudocode, not original source. Address: 0041b7ef */

void FUN_0041b7ef(void)

{
  int iVar1;
  uint local_c;
  byte *local_8;
  
  iVar1 = FUN_0041b51e((uint *)s_DATA_E5_0048bb60,2,DAT_00496f60);
  if (iVar1 != 0) {
    local_8 = DAT_00496f60;
    for (local_c = 0; local_c < 0x3a; local_c = local_c + 1) {
      local_8 = FUN_0040dcce(&DAT_004aeb68 + local_c * 0x28,local_8);
    }
  }
  return;
}

