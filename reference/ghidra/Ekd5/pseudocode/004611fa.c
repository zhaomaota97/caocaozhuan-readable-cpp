/* Ghidra pseudocode, not original source. Address: 004611fa */

void __cdecl FUN_004611fa(byte *param_1,HGLOBAL param_2,byte *param_3,HGLOBAL param_4,int param_5)

{
  BOOL BVar1;
  int iVar2;
  
  BVar1 = IsWindowVisible(DAT_004b5fd8);
  if (BVar1 != 0) {
    FUN_0041e5db();
    FUN_0047d1f1(0,0x12,0);
    if (param_5 == 0) {
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e251((int)param_1,(int)param_2,(uint)(param_3 + (1 - (int)param_1)),1,
                   (char *)(iVar2 + 0x10e00));
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e251((int)param_1,(int)param_4,(uint)(param_3 + (1 - (int)param_1)),1,
                   (char *)(iVar2 + 0x11300));
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e251((int)param_1,(int)param_2,1,(int)param_4 + (1 - (int)param_2),
                   (char *)(iVar2 + 0x11800));
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e251((int)param_3,(int)param_2,1,(int)param_4 + (1 - (int)param_2),
                   (char *)(iVar2 + 0x11d00));
      FUN_0047dbc3((int)param_1,(int)param_2,(int)param_3,(int)param_4,1);
    }
    else {
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e09b(param_1,param_2,(uint)(param_3 + (1 - (int)param_1)),1,(byte *)(iVar2 + 0x10e00))
      ;
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e09b(param_1,param_4,(uint)(param_3 + (1 - (int)param_1)),1,(byte *)(iVar2 + 0x11300))
      ;
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e09b(param_1,param_2,1,(int)param_4 + (1 - (int)param_2),(byte *)(iVar2 + 0x11800));
      iVar2 = FUN_0047fa40(&DAT_004af478,0,0,4);
      FUN_0047e09b(param_3,param_2,1,(int)param_4 + (1 - (int)param_2),(byte *)(iVar2 + 0x11d00));
    }
    FUN_0047d1f1(0,0x1f,0);
    FUN_0041e5f6();
  }
  return;
}

