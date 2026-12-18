/* Ghidra pseudocode, not original source. Address: 0044201b */

void __thiscall FUN_0044201b(void *this,byte param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  undefined2 *puVar4;
  char *pcVar5;
  byte *pbVar6;
  uint uVar7;
  uint extraout_ECX;
  byte bVar8;
  byte bVar9;
  byte bVar10;
  undefined4 unaff_EBX;
  undefined4 uVar11;
  undefined1 uVar12;
  uint local_50;
  undefined2 local_4c [2];
  uint local_48;
  uint local_44;
  HGLOBAL local_40;
  undefined1 local_3c [4];
  byte *local_38;
  uint local_34;
  int local_30;
  HGLOBAL local_2c;
  byte *local_28;
  uint local_24;
  uint local_20;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_10;
  int local_c;
  undefined1 local_8 [4];
  
  iVar3 = FUN_00451a93(0x4b4250);
  local_18 = CONCAT31(local_18._1_3_,(char)(iVar3 / 0x30));
  iVar3 = FUN_00451aa4(0x4b4250);
  local_20 = CONCAT31(local_20._1_3_,(char)(iVar3 / 0x30));
  cVar2 = (char)local_18;
  iVar3 = FUN_00455e44(0x4b4250);
  bVar8 = cVar2 + (char)(iVar3 / 0x30);
  cVar2 = (char)local_20;
  iVar3 = FUN_00455e6b(0x4b4250);
  bVar9 = cVar2 + (char)(iVar3 / 0x30);
  cVar2 = *(char *)((int)this + 6);
  iVar3 = FUN_00451a93(0x4b4250);
  local_1c = CONCAT31(local_1c._1_3_,cVar2 - (char)(iVar3 / 0x30));
  cVar2 = *(char *)((int)this + 7);
  iVar3 = FUN_00451aa4(0x4b4250);
  bVar10 = cVar2 - (char)(iVar3 / 0x30);
  local_14 = CONCAT31(local_14._1_3_,bVar10);
  local_48 = CONCAT31(local_48._1_3_,(char)local_1c);
  local_50 = (uint)bVar10;
  puVar4 = (undefined2 *)FUN_004359f5((undefined1 *)((int)this + 6),(uint)param_1);
  local_4c[0] = *puVar4;
  bVar1 = FUN_00435884((byte *)((int)this + 6));
  local_44 = CONCAT31(local_44._1_3_,bVar1);
  bVar1 = FUN_00435884((byte *)local_4c);
  local_34 = CONCAT31(local_34._1_3_,bVar1);
  switch(param_1) {
  case 0:
    *(undefined1 *)((int)this + 0xf) = 0;
    local_30 = FUN_0043e515((uint)*(byte *)((int)this + 4));
    local_30 = local_30 * 0x1200;
    if (((int)(local_20 & 0xff) < (int)(*(byte *)((int)this + 7) - 1)) || ((local_20 & 0xff) == 0))
    {
      local_14 = CONCAT31(local_14._1_3_,(char)local_14 + -1);
    }
    else {
      FUN_00454b7e(&DAT_004b4250,local_18 & 0xff,(local_20 & 0xff) - 1,'\0');
      local_50 = (uint)(byte)(bVar10 + 1);
    }
    break;
  case 1:
    *(undefined1 *)((int)this + 0xf) = 1;
    local_30 = FUN_0043e515((uint)*(byte *)((int)this + 4));
    local_30 = local_30 * 0x1200;
    FUN_0043fd34(this,1);
    if ((*(byte *)((int)this + 6) + 1 < (uint)bVar8) || (DAT_004b422c <= bVar8)) {
      local_1c = CONCAT31(local_1c._1_3_,(char)local_1c + '\x01');
    }
    else {
      FUN_00454b7e(&DAT_004b4250,(local_18 & 0xff) + 1,local_20 & 0xff,'\0');
      local_48 = CONCAT31(local_48._1_3_,(char)local_48 + -1);
    }
    break;
  case 2:
    *(undefined1 *)((int)this + 0xf) = 2;
    local_30 = FUN_0043e515((uint)*(byte *)((int)this + 4));
    local_30 = local_30 * 0x1200;
    if ((*(byte *)((int)this + 7) + 1 < (uint)bVar9) || (DAT_004b422d <= bVar9)) {
      local_14 = CONCAT31(local_14._1_3_,(char)local_14 + '\x01');
    }
    else {
      FUN_00454b7e(&DAT_004b4250,local_18 & 0xff,(local_20 & 0xff) + 1,'\0');
      local_50 = (uint)(byte)(bVar10 - 1);
    }
    break;
  case 3:
    *(undefined1 *)((int)this + 0xf) = 3;
    local_30 = FUN_0043e515((uint)*(byte *)((int)this + 4));
    local_30 = local_30 * 0x1200;
    FUN_0043fd34(this,0);
    if (((int)(local_18 & 0xff) < (int)(*(byte *)((int)this + 6) - 1)) || ((local_18 & 0xff) == 0))
    {
      local_1c = CONCAT31(local_1c._1_3_,(char)local_1c + -1);
    }
    else {
      FUN_00454b7e(&DAT_004b4250,(local_18 & 0xff) - 1,local_20 & 0xff,'\0');
      local_48 = CONCAT31(local_48._1_3_,(char)local_48 + '\x01');
    }
  }
  local_28 = (byte *)((local_48 & 0xff) * 0x30);
  local_2c = (HGLOBAL)(local_50 * 0x30 + 0x38);
  local_38 = (byte *)((local_1c & 0xff) * 0x30);
  local_40 = (HGLOBAL)((local_14 & 0xff) * 0x30 + 0x38);
  local_8[0] = 0x30;
  local_8[1] = 0xc;
  local_8[2] = 6;
  local_3c[0] = 0x30;
  local_3c[1] = 0x18;
  local_3c[2] = 0xc;
  iVar3 = FUN_0043ff6e(this);
  if (iVar3 == 0) {
    bVar1 = FUN_0041c310(0x4b0770);
    local_10 = CONCAT31(local_10._1_3_,local_8[bVar1]);
  }
  else {
    bVar1 = FUN_0041c310(0x4b0770);
    local_10 = CONCAT31(local_10._1_3_,local_3c[bVar1]);
  }
  iVar3 = FUN_0047fa40(&DAT_004aab80,0,0,4);
  local_c = (uint)*(byte *)((int)this + 4) * 0x6300 + local_30 + iVar3;
  pcVar5 = (char *)FUN_0040e090(&DAT_004ae4c8);
  FUN_0047e251((int)local_38,(int)local_40,0x30,0x30,pcVar5);
  uVar7 = local_10 & 0xff;
  for (local_24 = uVar7; uVar12 = (undefined1)unaff_EBX, local_24 < 0x31;
      local_24 = local_24 + (local_10 & 0xff)) {
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0041e5db();
    FUN_004036f9(local_48 & 0xff,local_50);
    if (((local_44 & 0xff) != 0xff) && (*(char *)((int)this + 0xf) != '\0')) {
      FUN_0043eb1f(local_28,local_2c,local_44 & 0xff);
    }
    uVar11 = 0;
    pbVar6 = (byte *)FUN_0040e090(&DAT_004ae4c8);
    FUN_00451913(local_38,local_40,0x30,0x30,pbVar6,uVar11);
    FUN_0045137c((byte *)((local_48 & 0xff) * 0x30 +
                         ((local_1c & 0xff) - (local_48 & 0xff)) * local_24),
                 (HGLOBAL)(local_50 * 0x30 + 0x38 + ((local_14 & 0xff) - local_50) * local_24),0x30,
                 0x30,(uint)*(byte *)((int)this + 4),
                 (undefined4 *)(local_c + ((local_24 - 1) / 0x18) * 0x900));
    if (((local_34 & 0xff) != 0xff) && (*(char *)((int)this + 0xf) == '\x02')) {
      FUN_0043eb1f(local_38,local_40,local_34 & 0xff);
    }
    if (((local_44 & 0xff) != 0xff) && (*(char *)((int)this + 0xf) == '\0')) {
      FUN_0043eb1f(local_28,local_2c,local_44 & 0xff);
    }
    FUN_0041e5f6();
    FUN_0042c4e0();
    uVar7 = extraout_ECX;
  }
  uVar7 = CONCAT22((short)(uVar7 >> 0x10),local_4c[0]);
  cVar2 = FUN_0043b470(this);
  FUN_0043f38b(cVar2,uVar7,uVar12);
  return;
}

