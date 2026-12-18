/* Ghidra pseudocode, not original source. Address: 004475be */

void __thiscall FUN_004475be(void *this,int param_1,int param_2,int param_3)

{
  uint uVar1;
  int iVar2;
  undefined1 *puVar3;
  int iVar4;
  byte *pbVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  int iVar8;
  byte bVar9;
  byte *local_130;
  uint local_128;
  int local_118 [65];
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048558a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  uVar1 = FUN_0043fc48(*(int **)(param_2 + 4));
  local_14 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0xffffffc0) + 0x20;
  iVar2 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0xffffff80) + 0x40;
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar3 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,uVar1 & 0xff,puVar3);
  FUN_004192c5(local_118);
  iVar4 = FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
  if (param_3 == 0) {
    local_130 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x39300,0,4);
  }
  else {
    local_130 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x38a00,0,4);
    pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
    if (*(char *)(param_1 + 0xe) != '\x01') {
      FUN_0041ee53(0x30,0x30,(int)local_130,(int)pbVar5);
      local_130 = pbVar5;
    }
  }
  FUN_00430a76(local_130,iVar4,0x30,0x30);
  for (local_128 = 0; local_128 < 8; local_128 = local_128 + 1) {
    FUN_0041e5db();
    FUN_00443aed(this,0,1);
    switch(local_128) {
    case 0:
      FUN_00443aed(this,param_2,0);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10 + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar2;
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      break;
    case 1:
      FUN_00443aed(this,param_2,0);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)((*(int *)(param_1 + 0x20) + -0x10) - iVar2),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(((*(int *)(param_1 + 0x20) + -0x10) - iVar2) + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10 + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar2;
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      break;
    case 2:
      if (param_3 == 0) {
        FUN_0047467a(&DAT_004b69b0,0x24,1);
        uVar1 = 0x4000;
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
        FUN_0047fcfd(puVar7,puVar6,uVar1);
        bVar9 = 0xc;
        iVar8 = 0x60;
        iVar4 = 0x60;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_004303c0(pbVar5,iVar4,iVar8,bVar9);
        iVar4 = param_2;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar5,iVar4);
      }
      else {
        FUN_0047467a(&DAT_004b69b0,0x1f,1);
        iVar4 = param_2;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar5,iVar4);
      }
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10 + iVar2 * -2),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10 + iVar2 * -2 + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
      FUN_00443c1d(this,(byte *)((*(int *)(param_1 + 0x20) + -0x10) - iVar2),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
      FUN_00443c1d(this,(byte *)(((*(int *)(param_1 + 0x20) + -0x10) - iVar2) + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10 + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar2;
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      break;
    case 3:
      if (param_3 == 0) {
        uVar1 = 0x4000;
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
        FUN_0047fcfd(puVar7,puVar6,uVar1);
        bVar9 = 0xc;
        iVar8 = 0x60;
        iVar4 = 0x60;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_004303c0(pbVar5,iVar4,iVar8,bVar9);
        iVar4 = param_2;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar5,iVar4);
      }
      else {
        iVar4 = param_2;
        pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
        FUN_00443c1d(this,(byte *)(*(int *)(param_2 + 0x20) + local_14),
                     *(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar5,iVar4);
      }
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
      FUN_00443c1d(this,(byte *)((*(int *)(param_1 + 0x20) + -0x10) - iVar2),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
      FUN_00443c1d(this,(byte *)(((*(int *)(param_1 + 0x20) + -0x10) - iVar2) + local_14),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
      break;
    case 4:
    case 5:
    case 6:
    case 7:
      iVar4 = param_2;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x10000,0,4);
      FUN_00443c1d(this,*(byte **)(param_2 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar5,
                   iVar4);
      iVar4 = param_1;
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
      FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                   (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,pbVar5,iVar4);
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

