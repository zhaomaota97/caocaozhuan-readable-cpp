/* Ghidra pseudocode, not original source. Address: 00448ff5 */

void __fastcall FUN_00448ff5(void *param_1)

{
  byte *pbVar1;
  
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_0047d1f1(4,0x1f,0);
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047e09b(*(byte **)((int)param_1 + 0x68),*(HGLOBAL *)((int)param_1 + 0x70),0x270,0x180,pbVar1)
  ;
  FUN_00443aed(param_1,(int)param_1 + 0x30,1);
  FUN_00443aed(param_1,(int)param_1 + 4,0);
  FUN_0041e5f6();
  FUN_00443653((int)param_1);
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443aed(param_1,(int)param_1 + 0x30,1);
  FUN_00443aed(param_1,(int)param_1 + 4,0);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,10);
  FUN_0042c4e0();
  return;
}

