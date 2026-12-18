/* Ghidra pseudocode, not original source. Address: 0042bf8a */

void FUN_0042bf8a(void)

{
  int iVar1;
  int iVar2;
  uint uVar3;
  
  do {
    FUN_00417966(&DAT_00492f90);
    FUN_00417980(&DAT_00492f90);
    FUN_004607ff();
    FUN_0041023c(0x492f90);
    iVar1 = FUN_0041bf67();
    DAT_004abf9c = 0;
    if (iVar1 == 0xffff) {
      DAT_004abf9c = 0;
      return;
    }
    FUN_0041e5c2();
    FUN_0041e68f();
    iVar2 = FUN_00417ed2();
    if (iVar2 == 0) {
      return;
    }
    SetActiveWindow(DAT_004b6a68);
    if (iVar1 == 0) {
      FUN_00474619(0x4b69b8);
      FUN_0041023c(0x492f90);
      FUN_0040bba8();
    }
    while( true ) {
      do {
        uVar3 = FUN_0042c223();
        if (((uVar3 & 0x44) != 0) || ((uVar3 & 0x20) != 0)) goto LAB_0042c06d;
      } while ((uVar3 & 8) == 0);
      iVar1 = FUN_00417ed2();
      if (iVar1 == 0) break;
      FUN_00473179(0x4b6930);
    }
LAB_0042c06d:
    if ((uVar3 & 0x60) == 0) {
      return;
    }
    iVar1 = FUN_0042c0a2();
    if (iVar1 == 0) {
      return;
    }
    FUN_0042c858(1);
    FUN_004759bc(0);
    FUN_0042bd60();
  } while( true );
}

