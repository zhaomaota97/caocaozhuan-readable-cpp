/* Ghidra pseudocode, not original source. Address: 0041bf67 */

int FUN_0041bf67(void)

{
  bool bVar1;
  undefined3 extraout_var;
  int iVar2;
  
  DAT_0048b4c8 = 0xff;
  DAT_00496f60 = FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047fd13((undefined4 *)&DAT_004a1128,0x16,0);
  FUN_0041b639();
  FUN_0040cb81((undefined2 *)&DAT_004b0770);
  FUN_004745fe(&DAT_004b69b8,0x12);
  do {
    DialogBoxParamA(DAT_004b6a60,(LPCSTR)0xc1,DAT_004b6a68,FUN_0041c069,0);
    switch(DAT_0049773c) {
    case 0:
      DAT_0048b4c8 = 0;
      break;
    case 1:
      FUN_0041a347();
      break;
    case 2:
      FUN_0041bf43();
      break;
    case 3:
      return 0xffff;
    }
  } while (DAT_0048b4c8 == 0xff);
  bVar1 = FUN_00479bbd();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    FUN_00474bd7(&DAT_0048b608);
    FUN_0047c0e9();
    iVar2 = 0xffff;
  }
  else {
    FUN_00426c32();
    DAT_0048bad8 = 0xffff;
    iVar2 = DAT_0048b4c8;
  }
  return iVar2;
}

