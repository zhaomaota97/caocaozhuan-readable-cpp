/* Ghidra pseudocode, not original source. Address: 00446db6 */

void __thiscall FUN_00446db6(void *this,int param_1,int param_2,int param_3)

{
  byte *pbVar1;
  int iVar2;
  uint local_124;
  int local_118 [65];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048555e;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0043fc48(*(int **)(param_2 + 4));
  local_14 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0x180) - 0xc0;
  FUN_004032b0(local_118);
  local_8 = 0;
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_2 + 0xd) * 0x6300 + 0x4800,0,4);
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
  FUN_00430a76(pbVar1,iVar2,0x30,0x30);
  if (*(char *)(param_1 + 0xe) == '\x01') {
    *(undefined1 *)(param_2 + 0xe) = 1;
    FUN_0043fd34(*(void **)(param_2 + 4),1);
  }
  else {
    *(undefined1 *)(param_2 + 0xe) = 3;
    FUN_0043fd34(*(void **)(param_2 + 4),0);
  }
  pbVar1 = (byte *)FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_2 + 0xd) * 0x6300 + 0x4800,0,4);
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
  FUN_00430a76(pbVar1,iVar2,0x30,0x30);
  FUN_00445e14(this,param_1,param_2,param_3);
  for (local_124 = 0; local_124 < 6; local_124 = local_124 + 1) {
    FUN_0041e5db();
    FUN_00443aed(this,0,1);
    switch(local_124) {
    case 0:
    case 1:
      FUN_0047467a(&DAT_004b69b0,7,1);
      iVar2 = param_1;
      pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,(local_124 + 2) * 0x4000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar1,iVar2);
      break;
    case 2:
    case 3:
    case 4:
      iVar2 = param_1;
      pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar1,iVar2);
      break;
    case 5:
      *(int *)(param_2 + 0x20) = *(int *)(param_2 + 0x20) + local_14;
      iVar2 = param_1;
      pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar1,iVar2);
      iVar2 = param_2;
      pbVar1 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
      FUN_00443c1d(this,*(byte **)(param_2 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar1,
                   iVar2);
    }
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

