/* Ghidra pseudocode, not original source. Address: 004490da */

void __thiscall FUN_004490da(void *this,int param_1)

{
  bool bVar1;
  byte bVar2;
  undefined2 uVar3;
  int *piVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  byte *pbVar7;
  undefined3 extraout_var;
  uint uVar8;
  uint uVar9;
  undefined2 extraout_var_00;
  int *piVar10;
  int iVar11;
  uint uVar12;
  int *piVar13;
  int iVar14;
  HGLOBAL local_38;
  byte *local_34;
  int local_30;
  int local_2c;
  HGLOBAL local_28;
  byte *local_24;
  
  piVar4 = (int *)((int)this + 0x30);
  piVar10 = (int *)((int)this + 4);
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  FUN_0041e5db();
  if (param_1 == 0) {
    if (*(int *)((int)this + 0x54) == 0x60) {
      local_34 = *(byte **)((int)this + 0x50);
    }
    else {
      local_34 = (byte *)(*(int *)((int)this + 0x50) + -0x10);
    }
    if (*(int *)((int)this + 0x54) == 0x60) {
      local_38 = *(HGLOBAL *)((int)this + 0x80);
    }
    else {
      local_38 = (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10);
    }
    uVar12 = 0x4000;
    puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1c000,0,4);
    FUN_0047fcfd(puVar6,puVar5,uVar12);
    iVar14 = *(int *)((int)this + 0x54);
    iVar11 = *(int *)((int)this + 0x54);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    FUN_0043087a(pbVar7,iVar11,iVar14);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
    FUN_0047e09b(*(byte **)((int)this + 0x68),*(HGLOBAL *)((int)this + 0x70),0x270,0x180,pbVar7);
    FUN_00443a0d(this,1,1);
    FUN_00443aed(this,(int)piVar10,1);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    FUN_00443c1d(this,local_34,local_38,*(uint *)((int)this + 0x54),*(int *)((int)this + 0x54),
                 pbVar7,(int)piVar4);
  }
  else {
    if (*(int *)((int)this + 0x28) == 0x60) {
      local_24 = *(byte **)((int)this + 0x24);
    }
    else {
      local_24 = (byte *)(*(int *)((int)this + 0x24) + -0x10);
    }
    if (*(int *)((int)this + 0x28) == 0x60) {
      local_28 = *(HGLOBAL *)((int)this + 0x80);
    }
    else {
      local_28 = (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10);
    }
    uVar12 = 0x4000;
    puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x20000,0,4);
    FUN_0047fcfd(puVar6,puVar5,uVar12);
    iVar14 = *(int *)((int)this + 0x28);
    iVar11 = *(int *)((int)this + 0x28);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    FUN_0043087a(pbVar7,iVar11,iVar14);
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004aab68,0,0,4);
    FUN_0047e09b(*(byte **)((int)this + 0x68),*(HGLOBAL *)((int)this + 0x70),0x270,0x180,pbVar7);
    FUN_00443a0d(this,0,1);
    FUN_00443aed(this,(int)piVar4,1);
    piVar13 = piVar10;
    pbVar7 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x18000,0,4);
    FUN_00443c1d(this,local_24,local_28,*(uint *)((int)this + 0x28),*(int *)((int)this + 0x28),
                 pbVar7,(int)piVar13);
    bVar1 = FUN_0043ff54(*(int *)((int)this + 0x34));
    if (CONCAT31(extraout_var,bVar1) != 0) {
      bVar2 = FUN_004065d0(*piVar4);
      uVar12 = (uint)bVar2;
      bVar2 = FUN_004065d0(*piVar10);
      uVar8 = (uint)bVar2;
      if (uVar12 < uVar8) {
        if ((uVar8 - uVar12) * 8 + 0x20 < 0xc9) {
          local_2c = (uVar8 - uVar12) * 8 + 0x20;
        }
        else {
          local_2c = 200;
        }
        *(int *)((int)this + 0x84) = local_2c;
      }
      else {
        uVar9 = FUN_0047fa9e(0x20,(uVar12 - uVar8) * 4);
        if (uVar9 < 10) {
          local_30 = 10;
        }
        else {
          local_30 = FUN_0047fa9e(0x20,(uVar12 - uVar8) * 4);
        }
        *(int *)((int)this + 0x84) = local_30;
      }
      uVar3 = FUN_00406630(0x492f90);
      if (*(int *)((int)this + 0xc) == CONCAT22(extraout_var_00,uVar3)) {
        *(int *)((int)this + 0x84) = *(int *)((int)this + 0x84) << 1;
      }
    }
  }
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  return;
}

