/* Ghidra pseudocode, not original source. Address: 0045576d */

void __thiscall FUN_0045576d(void *this,byte *param_1,int param_2)

{
  undefined1 uVar1;
  char *pcVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  undefined4 *puVar6;
  byte bVar7;
  byte bVar8;
  undefined4 uVar9;
  uint uVar10;
  byte local_11c [256];
  uint local_1c;
  uint local_18;
  int local_14;
  uint local_10;
  uint local_c;
  byte local_8;
  undefined3 uStack_7;
  
  bVar7 = *param_1 - (char)(*(int *)((int)this + 4) / 0x30);
  local_10 = CONCAT31(local_10._1_3_,bVar7);
  bVar8 = param_1[1] - (char)(*(int *)((int)this + 8) / 0x30);
  local_c = CONCAT31(local_c._1_3_,bVar8);
  iVar3 = *(int *)((int)this + 0x14);
  local_18 = CONCAT31(local_18._1_3_,(char)(*(int *)((int)this + 0x14) / 0x60));
  iVar5 = *(int *)((int)this + 0x3c);
  local_14 = (uint)bVar8 * 0x30 + *(int *)((int)this + 0x40);
  uVar1 = FUN_00435991(param_1);
  _local_8 = CONCAT31(uStack_7,uVar1);
  if ((*param_1 != 0xff) || (param_1[1] != 0xff)) {
    FUN_0045461c(this);
    FUN_0045218f(this,(byte)local_10,(byte)local_c,1,1);
    pcVar2 = (char *)FUN_0040e090(&DAT_004ae4c8);
    FUN_0047e251((uint)bVar7 * 0x30 + iVar5,local_14,0x30,0x30,pcVar2);
    FUN_004544d3(this,param_1);
    bVar7 = (byte)local_10 + ((((iVar3 / 0x60 & 0xffU) <= (local_10 & 0xff)) - 1U & 4) - 3);
    local_10 = CONCAT31(local_10._1_3_,bVar7);
    bVar8 = (byte)local_c + ((local_c & 0xff) < (local_18 & 0xff)) + -1;
    local_c = CONCAT31(local_c._1_3_,bVar8);
    iVar3 = (uint)bVar7 * 0x30 + *(int *)((int)this + 0x3c);
    local_14 = (uint)bVar8 * 0x30 + *(int *)((int)this + 0x40);
    FUN_0041e5db();
    FUN_00453c17(this,(byte)local_10,(byte)local_c,3,2);
    uVar9 = 0;
    pbVar4 = (byte *)FUN_0040e090(&DAT_004ae4c8);
    FUN_00451913((byte *)(iVar3 + 8),(HGLOBAL)(local_14 + 8),0x30,0x30,pbVar4,uVar9);
    FUN_0040ed36(&DAT_00492f38,4);
    FUN_0040ec84(&DAT_00492f38,0x12);
    FUN_0040ecbc(&DAT_00492f38,0);
    MoveToXY(&DAT_00492f38,(int)(iVar3 + 0x40 + (iVar3 + 0x40 >> 0x1f & 7U)) >> 3,local_14 + 0xc);
    FUN_0040faa0();
    MoveToXY(&DAT_00492f38,(int)(iVar3 + 0x40 + (iVar3 + 0x40 >> 0x1f & 7U)) >> 3,local_14 + 0x28);
    iVar5 = FUN_00435182(local_8);
    if (iVar5 == 0) {
      iVar5 = FUN_00455c3a(local_8);
      if (iVar5 != 0) {
        FUN_0040ec84(&DAT_00492f38,0x15);
        FUN_0040faa0();
      }
    }
    else {
      FUN_0040ec84(&DAT_00492f38,0x35);
      FUN_0040faa0();
    }
    FUN_0040ec84(&DAT_00492f38,0x12);
    for (local_1c = 0; local_1c < 4; local_1c = local_1c + 1) {
      uVar10 = 0x100;
      pbVar4 = local_11c;
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004aeb50,local_1c * 0x100 + 0x1a5c0,0,4);
      FUN_0047fcfd(puVar6,(undefined4 *)pbVar4,uVar10);
      FUN_0043087a(local_11c,0x10,0x10);
      FUN_00451913((byte *)(iVar3 + 0x10 + local_1c * 0x20),(HGLOBAL)(local_14 + 0x44),0x10,0x10,
                   local_11c,4);
    }
    iVar5 = FUN_00420ab6(local_8);
    if (iVar5 != 0) {
      uVar9 = 4;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a5c0,0,4);
      FUN_00451913((byte *)(iVar3 + 0x10),(HGLOBAL)(local_14 + 0x44),0x10,0x10,pbVar4,uVar9);
    }
    iVar5 = FUN_00420b17(local_8);
    if (iVar5 != 0) {
      uVar9 = 4;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a6c0,0,4);
      FUN_00451913((byte *)(iVar3 + 0x30),(HGLOBAL)(local_14 + 0x44),0x10,0x10,pbVar4,uVar9);
    }
    iVar5 = FUN_00420b98(local_8);
    if (iVar5 != 0) {
      uVar9 = 4;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a7c0,0,4);
      FUN_00451913((byte *)(iVar3 + 0x50),(HGLOBAL)(local_14 + 0x44),0x10,0x10,pbVar4,uVar9);
    }
    iVar5 = FUN_00420b42(local_8);
    if (iVar5 != 0) {
      uVar9 = 4;
      pbVar4 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a8c0,0,4);
      FUN_00451913((byte *)(iVar3 + 0x70),(HGLOBAL)(local_14 + 0x44),0x10,0x10,pbVar4,uVar9);
    }
    FUN_0041e5f6();
    if (param_2 != 0) {
      FUN_0042c600();
      FUN_00455cb2(this);
      FUN_0042c600();
      FUN_00453e81(this,1);
      FUN_00453e32(this);
    }
  }
  return;
}

