/* Ghidra pseudocode, not original source. Address: 00444a7c */

void __thiscall FUN_00444a7c(void *this,int param_1,int param_2)

{
  char cVar1;
  int iVar2;
  int iVar3;
  uint local_c;
  
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar3 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300 + 0x2400,0,4);
  for (local_c = 0; local_c < 2; local_c = local_c + 1) {
    FUN_00430a76((byte *)(iVar3 + local_c * 0x900),iVar2 + local_c * 0x4000,0x30,0x30);
  }
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    cVar1 = FUN_0043b470(*(int **)(param_1 + 4));
    FUN_0043f4d3(cVar1);
    if (*(char *)(param_1 + 0xe) == '\x01') {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 0x18;
    }
    else {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -0x18;
    }
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar2 + (local_c >> 1) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  return;
}

