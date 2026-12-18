/* Ghidra pseudocode, not original source. Address: 00450036 */

void __cdecl
FUN_00450036(uint param_1,byte param_2,int param_3,int param_4,uint param_5,uint param_6,
            uint param_7,int param_8)

{
  char cVar1;
  byte bVar2;
  int iVar3;
  undefined *this;
  undefined2 *puVar4;
  byte *pbVar5;
  char *pcVar6;
  undefined2 extraout_var;
  uint uVar7;
  undefined4 uVar8;
  undefined2 local_38 [2];
  uint local_34;
  uint local_30;
  byte local_2c;
  undefined1 local_2b;
  int local_28;
  int local_24;
  uint local_20;
  int local_1c;
  byte local_18;
  undefined3 uStack_17;
  uint local_14;
  uint local_10;
  uint local_c;
  int local_8;
  
  iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  this = &DAT_004a1b68 + iVar3 * 0x48;
  puVar4 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  local_38[0] = *puVar4;
  FUN_0044fc4b((undefined2 *)&local_2c,CONCAT22(extraout_var,local_38[0]),4,3,param_2);
  _local_18 = CONCAT31(uStack_17,local_2c);
  local_c = CONCAT31(local_c._1_3_,local_2b);
  iVar3 = FUN_00451a4f(0x4b4250);
  iVar3 = iVar3 + (uint)local_2c * 0x30;
  local_34 = ((int)(iVar3 + (iVar3 >> 0x1f & 7U)) >> 3) + 1;
  uVar7 = local_c & 0xff;
  local_24 = FUN_00451a60(0x4b4250);
  local_24 = uVar7 * 0x30 + local_24;
  uVar7 = FUN_004065f0(this,0);
  local_20 = (uint)((uVar7 & 0xff) != 0xff);
  uVar7 = FUN_004065f0(this,1);
  local_30 = (uint)((uVar7 & 0xff) != 0xff);
  local_8 = 0;
  local_1c = 0;
  cVar1 = FUN_00406650((int)this);
  if (cVar1 == -1) {
    param_5 = 0;
  }
  else {
    bVar2 = FUN_00406650((int)this);
    if (100 < param_5 + bVar2) {
      bVar2 = FUN_00406650((int)this);
      param_5 = 100 - bVar2;
    }
  }
  if (local_20 == 0) {
LAB_00450191:
    local_8 = 1;
    param_6 = 0;
  }
  else {
    uVar7 = FUN_00409680(this,0);
    if ((uVar7 & 0xff) == 0xff) goto LAB_00450191;
    if (local_20 != 0) {
      uVar7 = FUN_00409680(this,0);
      if (100 < param_6 + (uVar7 & 0xff)) {
        uVar7 = FUN_00409680(this,0);
        param_6 = 100 - (uVar7 & 0xff);
      }
    }
  }
  if (local_30 != 0) {
    uVar7 = FUN_00409680(this,1);
    if ((uVar7 & 0xff) != 0xff) {
      if (local_30 != 0) {
        uVar7 = FUN_00409680(this,1);
        if (100 < param_7 + (uVar7 & 0xff)) {
          uVar7 = FUN_00409680(this,1);
          param_7 = 100 - (uVar7 & 0xff);
        }
      }
      goto LAB_0045023d;
    }
  }
  local_1c = 1;
  param_7 = 0;
LAB_0045023d:
  FUN_0041e5db();
  FUN_00453c17(&DAT_004b4250,local_18,(byte)local_c,4,3);
  FUN_00453e81(&DAT_004b4250,1);
  FUN_004544d3(&DAT_004b4250,(byte *)local_38);
  FUN_0040ed36(&DAT_00492f38,4);
  FUN_0040ed0a(&DAT_00492f38,1);
  FUN_0040ec84(&DAT_00492f38,0x12);
  FUN_0040ecf4(&DAT_00492f38,0x2a);
  local_24 = local_24 + 8;
  MoveToXY(&DAT_00492f38,local_34,local_24);
  FUN_004430e0((int *)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  FUN_0040faa0();
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ecf4(&DAT_00492f38,0x1f);
  MoveToXY(&DAT_00492f38,local_34 + 9,local_24);
  FUN_004065d0((int)this);
  FUN_0040faa0();
  MoveToXY(&DAT_00492f38,local_34 + 0xe,local_24);
  FUN_0041df70((int *)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  FUN_0040faa0();
  uVar8 = 4;
  pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x180,0,4);
  FUN_00451913((byte *)(local_34 * 8 + 8),(HGLOBAL)(local_24 + 0x20),0x18,0x18,pbVar5,uVar8);
  uVar8 = 4;
  pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x3c0,0,4);
  FUN_00451913((byte *)(local_34 * 8 + 8),(HGLOBAL)(local_24 + 0x38),0x18,0x18,pbVar5,uVar8);
  uVar8 = 4;
  pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x600,0,4);
  FUN_00451913((byte *)(local_34 * 8 + 8),(HGLOBAL)(local_24 + 0x50),0x18,0x18,pbVar5,uVar8);
  if (local_20 != 0) {
    uVar8 = 4;
    pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1a9c0,0,4);
    FUN_00451913((byte *)(local_34 * 8 + 0x10),(HGLOBAL)(local_24 + 0x70),0x10,0x10,pbVar5,uVar8);
  }
  if (local_30 != 0) {
    uVar8 = 4;
    pbVar5 = (byte *)FUN_0047fa40(&DAT_004aeb50,0x1aac0,0,4);
    FUN_00451913((byte *)(local_34 * 8 + 0x68),(HGLOBAL)(local_24 + 0x70),0x10,0x10,pbVar5,uVar8);
  }
  pcVar6 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
  FUN_0047e251(local_34 * 8 + 0x28,local_24 + 0x20,0x98,0x68,pcVar6);
  uVar7 = FUN_00472c90((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  FUN_0045119f(0,local_34 * 8 + 0x28,local_24 + 0x20,this,uVar7);
  uVar7 = FUN_00472840((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
  FUN_0045119f(1,local_34 * 8 + 0x28,local_24 + 0x38,this,uVar7);
  bVar2 = FUN_00406650((int)this);
  FUN_0045119f(2,local_34 * 8 + 0x28,local_24 + 0x50,this,(uint)bVar2);
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ecf4(&DAT_00492f38,0x1f);
  if (local_20 != 0) {
    MoveToXY(&DAT_00492f38,local_34 + 5,local_24 + 0x70);
    if (local_8 == 0) {
      FUN_00409680(this,0);
      FUN_0040faa0();
    }
    else {
      FUN_0040faa0();
    }
  }
  if (local_30 != 0) {
    MoveToXY(&DAT_00492f38,local_34 + 0x10,local_24 + 0x70);
    if (local_1c == 0) {
      FUN_00409680(this,1);
      FUN_0040faa0();
    }
    else {
      FUN_0040faa0();
    }
  }
  FUN_0041e5f6();
  if (((param_3 != 0) || (param_4 != 0)) || (param_5 != 0)) {
    for (local_28 = 4; -1 < local_28; local_28 = local_28 + -1) {
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
      FUN_0041e5db();
      pbVar5 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0047e09b((byte *)(local_34 * 8 + 0x28),(HGLOBAL)(local_24 + 0x20),0x98,0x48,pbVar5);
      iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
      FUN_0045119f(0,local_34 * 8 + 0x28,local_24 + 0x20,this,
                   (iVar3 - param_3) + ((int)(param_3 + (param_3 >> 0x1f & 3U)) >> 2) * local_28);
      iVar3 = FUN_00472840((int)(&DAT_004b2c50 + (param_1 & 0xff) * 0x24));
      FUN_0045119f(1,local_34 * 8 + 0x28,local_24 + 0x38,this,
                   (iVar3 - param_4) + ((int)(param_4 + (param_4 >> 0x1f & 3U)) >> 2) * local_28);
      bVar2 = FUN_00406650((int)this);
      FUN_0045119f(2,local_34 * 8 + 0x28,local_24 + 0x50,this,
                   (bVar2 + param_5) - (param_5 >> 2) * local_28);
      FUN_0041e5f6();
    }
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
  }
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_0040ecf4(&DAT_00492f38,0x1f);
  local_14 = param_6 / 3;
  local_10 = param_7 / 3;
  if ((param_6 != 0) || (param_7 != 0)) {
    for (local_28 = 3; -1 < local_28; local_28 = local_28 + -1) {
      FUN_00403340(&DAT_004b1b18,1);
      FUN_0042c4e0();
      FUN_0041e5db();
      iVar3 = FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      FUN_0047e09b((byte *)(local_34 * 8 + 0x28),(HGLOBAL)(local_24 + 0x68),0x98,0x20,
                   (byte *)(iVar3 + 0x2ac0));
      if (local_20 != 0) {
        MoveToXY(&DAT_00492f38,local_34 + 5,local_24 + 0x70);
        if (local_8 == 0) {
          FUN_00409680(this,0);
          FUN_0040faa0();
        }
        else {
          FUN_0040faa0();
        }
      }
      if (local_30 != 0) {
        MoveToXY(&DAT_00492f38,local_34 + 0x10,local_24 + 0x70);
        if (local_1c == 0) {
          FUN_00409680(this,1);
          FUN_0040faa0();
        }
        else {
          FUN_0040faa0();
        }
      }
      FUN_0041e5f6();
    }
  }
  FUN_0040ed0a(&DAT_00492f38,0);
  FUN_00403340(&DAT_004b1b18,(-(uint)(param_8 != 0) & 4) + 4);
  FUN_0042c4e0();
  FUN_0045461c(&DAT_004b4250);
  FUN_00453e32(&DAT_004b4250);
  return;
}

