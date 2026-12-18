/* Ghidra pseudocode, not original source. Address: 00449cec */

void FUN_00449cec(void)

{
  bool bVar1;
  undefined3 extraout_var;
  uint uVar2;
  char *local_10;
  
  bVar1 = FUN_0040b922();
  if ((CONCAT31(extraout_var,bVar1) != 0) && (DAT_004b3d08 < 0x3a)) {
    FUN_00449de6(0);
    local_10 = (char *)FUN_0041c370(0x492f90);
    uVar2 = FUN_0047fc5a(local_10);
    if ((*local_10 == '\0') || (0xf9 < uVar2)) {
      local_10 = &DAT_0048e144;
    }
    FUN_00474b59(local_10,&DAT_0048e138,0);
    while (DAT_00497a70 != '\0') {
      FUN_0041e5f6();
    }
    FUN_0045a0ce(0);
    FUN_00449de6(1);
  }
  return;
}

