/* Ghidra pseudocode, not original source. Address: 0044620b */

void __thiscall FUN_0044620b(void *this,int param_1,int param_2,int param_3,int param_4)

{
  uint uVar1;
  undefined1 *puVar2;
  int iVar3;
  byte *pbVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  int iVar7;
  byte bVar8;
  byte *local_12c;
  uint local_124;
  int local_118 [65];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048551c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar1 = FUN_0043fc48(*(int **)(param_2 + 4));
  local_14 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0xffffffc0) + 0x20;
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,uVar1 & 0xff,puVar2);
  FUN_004192c5(local_118);
  iVar3 = FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
  if (param_4 == 0) {
    local_12c = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x39300,0,4);
  }
  else {
    local_12c = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x38a00,0,4);
    pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
    if (*(char *)(param_1 + 0xe) != '\x01') {
      FUN_0041ee53(0x30,0x30,(int)local_12c,(int)pbVar4);
      local_12c = pbVar4;
    }
  }
  FUN_00430a76(local_12c,iVar3,0x30,0x30);
  FUN_00445e14(this,param_1,param_2,param_3);
  for (local_124 = 0; local_124 < 6; local_124 = local_124 + 1) {
    FUN_0041e5db();
    FUN_00443aed(this,0,1);
    switch(local_124) {
    case 0:
    case 1:
      if (param_4 == 0) {
        FUN_0047467a(&DAT_004b69b0,0x24,1);
        uVar1 = 0x4000;
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
        FUN_0047fcfd(puVar6,puVar5,uVar1);
        bVar8 = 0xc;
        iVar7 = 0x60;
        iVar3 = 0x60;
        pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_004303c0(pbVar4,iVar3,iVar7,bVar8);
        iVar3 = param_2;
        pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar4,iVar3);
      }
      else {
        FUN_0047467a(&DAT_004b69b0,0x1f,1);
        iVar3 = param_2;
        pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar4,iVar3);
      }
      iVar3 = param_1;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,(local_124 + 2) * 0x4000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar4,iVar3);
      break;
    case 2:
    case 3:
    case 4:
    case 5:
      iVar3 = param_2;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
      FUN_00443c1d(this,*(byte **)(param_2 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar4,
                   iVar3);
      iVar3 = param_1;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar4,iVar3);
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

