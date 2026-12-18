/* Ghidra pseudocode, not original source. Address: 0042c4fa */

void FUN_0042c4fa(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  
  while( true ) {
    bVar1 = FUN_0042f7f0((uint *)&DAT_004b1b18);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      return;
    }
    iVar2 = FUN_00425c0d(&DAT_00497fb0);
    if (iVar2 != 0) break;
    FUN_0047eac4();
  }
  return;
}

