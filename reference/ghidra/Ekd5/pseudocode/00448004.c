/* Ghidra pseudocode, not original source. Address: 00448004 */

void __thiscall FUN_00448004(void *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  undefined4 *puVar4;
  undefined4 *puVar5;
  byte *pbVar6;
  int iVar7;
  byte bVar8;
  uint uVar9;
  uint local_14;
  
  iVar7 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0xffffffd0) + 0x18;
  iVar1 = (-(uint)(*(char *)(param_1 + 0xe) != '\x01') & 0xffffffa0) + 0x30;
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar3 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300 + 0x2400,0,4);
  for (local_14 = 0; local_14 < 2; local_14 = local_14 + 1) {
    FUN_00430a76((byte *)(iVar3 + local_14 * 0x900),iVar2 + local_14 * 0x4000,0x30,0x30);
  }
  uVar9 = 0x4000;
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
  puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
  FUN_0047fcfd(puVar5,puVar4,uVar9);
  bVar8 = 0xc;
  iVar3 = 0x60;
  iVar2 = 0x60;
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
  FUN_004303c0(pbVar6,iVar2,iVar3,bVar8);
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0x8000,0,4);
  iVar3 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_2 + 0xd) * 0x6300 + 0x2400,0,4);
  for (local_14 = 0; local_14 < 2; local_14 = local_14 + 1) {
    FUN_00430a76((byte *)(iVar3 + local_14 * 0x900),iVar2 + local_14 * 0x4000,0x30,0x30);
  }
  uVar9 = 0x4000;
  puVar4 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
  puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xc000,0,4);
  FUN_0047fcfd(puVar5,puVar4,uVar9);
  bVar8 = 0xc;
  iVar3 = 0x60;
  iVar2 = 0x60;
  pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
  FUN_004303c0(pbVar6,iVar2,iVar3,bVar8);
  for (local_14 = 0; local_14 < 8; local_14 = local_14 + 1) {
    if (local_14 < 4) {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar7;
      *(int *)(param_2 + 0x20) = *(int *)(param_2 + 0x20) - iVar7;
    }
    else {
      *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + iVar1;
      *(int *)(param_2 + 0x20) = *(int *)(param_2 + 0x20) - iVar1;
    }
    FUN_0041e5db();
    FUN_00443aed(this,0,1);
    if (*(int *)(param_1 + 0x20) == *(int *)(param_2 + 0x20)) {
      FUN_0047467a(&DAT_004b69b0,0x1f,1);
      iVar2 = param_1;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x14000,0,4);
      FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar6,
                   iVar2);
      iVar2 = param_2;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
      FUN_00443c1d(this,*(byte **)(param_2 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar6,
                   iVar2);
    }
    else {
      iVar2 = param_1;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,local_14 % 2 << 0xe,0,4);
      FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar6,
                   iVar2);
      iVar2 = param_2;
      pbVar6 = (byte *)FUN_0047fa40(&DAT_004ae4c8,(local_14 % 2) * 0x4000 + 0x8000,0,4);
      FUN_00443c1d(this,*(byte **)(param_2 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,pbVar6,
                   iVar2);
    }
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  return;
}

