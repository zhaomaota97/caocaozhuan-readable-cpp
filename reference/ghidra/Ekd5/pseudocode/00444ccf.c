/* Ghidra pseudocode, not original source. Address: 00444ccf */

void __thiscall FUN_00444ccf(void *this,int param_1,int param_2)

{
  byte *pbVar1;
  byte *pbVar2;
  
  if (*(char *)(param_1 + 0xe) == '\x01') {
    *(undefined1 *)(param_1 + 0xe) = 3;
    FUN_0043fd34(*(void **)(param_1 + 4),0);
  }
  else {
    *(undefined1 *)(param_1 + 0xe) = 1;
    FUN_0043fd34(*(void **)(param_1 + 4),1);
  }
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  pbVar2 = (byte *)FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300 + 0x4800,0,4);
  FUN_00430a76(pbVar2,(int)pbVar1,0x30,0x30);
  FUN_0047467a(&DAT_004b69b0,6,1);
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar1,
               param_1);
  FUN_0041e5f6();
  return;
}

