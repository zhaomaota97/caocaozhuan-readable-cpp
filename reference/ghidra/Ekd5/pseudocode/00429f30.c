/* Ghidra pseudocode, not original source. Address: 00429f30 */

void FUN_00429f30(void)

{
  int iVar1;
  int local_c;
  
  if (DAT_00498078 == 0xffff) {
    FUN_00460b9e(0x4b6028);
    FUN_0042b81b(0);
  }
  else {
    FUN_0041e5db();
    if (DAT_004a1108 == (byte *)0x0) {
      FUN_00460b9e(0x4b6028);
    }
    else {
      FUN_00460936(&DAT_004b6028,DAT_004a1108,DAT_00498078 & 0x7fff);
    }
    local_c = 0;
    if ((DAT_00498078 != 0xffff) && (DAT_00498078 != DAT_0049cee4)) {
      iVar1 = FUN_0042c88d();
      if (iVar1 != 0) {
        local_c = 1;
      }
    }
    FUN_0042b81b(local_c);
    FUN_0041e5f6();
  }
  return;
}

