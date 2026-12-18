/* Ghidra pseudocode, not original source. Address: 00444dad */

void __thiscall FUN_00444dad(void *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  uint local_c;
  
  iVar1 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar2 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300 + 0x2400,0,4);
  for (local_c = 0; local_c < 2; local_c = local_c + 1) {
    FUN_00430a76((byte *)(iVar2 + local_c * 0x900),iVar1 + local_c * 0x4000,0x30,0x30);
  }
  FUN_0047467a(&DAT_004b69b0,6,1);
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    if (*(char *)(param_1 + 0xe) == '\x01') {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -8;
    }
    else {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 8;
    }
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar1 + (local_c >> 1) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  return;
}

