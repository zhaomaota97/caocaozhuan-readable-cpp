/* Ghidra pseudocode, not original source. Address: 0043cddd */

void __fastcall FUN_0043cddd(int *param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  bool bVar4;
  int iVar5;
  int iVar6;
  undefined3 extraout_var;
  undefined *this;
  uint uVar7;
  uint extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  uint extraout_EDX_02;
  undefined4 extraout_EDX_03;
  uint extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined8 uVar8;
  uint local_1c;
  uint local_18;
  uint local_14;
  uint local_c;
  uint local_8;
  
  this = &DAT_004a1b68 + *param_1 * 0x48;
  local_c = 0;
  local_18 = 0;
  local_1c = 0;
  local_14 = 0;
  local_8 = 0;
  cVar1 = FUN_00418c90((int)param_1);
  if (cVar1 == '\x02') {
    uVar2 = FUN_00435991((byte *)((int)param_1 + 6));
    uVar8 = FUN_004351c0((byte *)((int)param_1 + 6));
    uVar7 = (uint)((ulonglong)uVar8 >> 0x20);
    if ((int)uVar8 != 0) {
      iVar5 = FUN_0040721b(this,uVar7);
      iVar6 = FUN_0043d0b1(uVar2);
      local_c = (uint)(iVar6 * iVar5) / 100;
      uVar7 = (uint)(iVar6 * iVar5) % 100;
    }
    iVar5 = FUN_00407a09(this,uVar7,'\x12');
    uVar7 = extraout_EDX;
    if (iVar5 != 0) {
      uVar8 = FUN_0040721b(this,extraout_EDX);
      bVar3 = FUN_00407af2(this,(int)((ulonglong)uVar8 >> 0x20),'\x12');
      uVar7 = local_c + (uint)uVar8 / (uint)bVar3;
      local_c = uVar7;
    }
    if (local_c != 0) {
      iVar5 = param_1[4];
      uVar8 = FUN_0040721b(this,uVar7);
      uVar7 = (uint)((ulonglong)uVar8 >> 0x20);
      if ((uint)uVar8 < iVar5 + local_c) {
        uVar8 = FUN_0040721b(this,uVar7);
        uVar7 = (uint)((ulonglong)uVar8 >> 0x20);
        local_c = (int)uVar8 - param_1[4];
      }
    }
    iVar5 = FUN_00407a09(this,uVar7,'\x13');
    if (iVar5 != 0) {
      bVar3 = FUN_00407af2(this,extraout_EDX_00,'\x13');
      local_18 = (uint)bVar3;
      iVar5 = param_1[5];
      uVar8 = FUN_0040724a(this,param_1);
      if ((uint)uVar8 < iVar5 + local_18) {
        iVar5 = FUN_0040724a(this,(int)((ulonglong)uVar8 >> 0x20));
        local_18 = iVar5 - param_1[5];
      }
    }
    bVar4 = FUN_0043ff54((int)param_1);
    if (CONCAT31(extraout_var,bVar4) != 0) {
      iVar5 = FUN_00407a09(this,extraout_EDX_01,'\x15');
      uVar7 = extraout_EDX_02;
      if (iVar5 != 0) {
        bVar3 = FUN_00407af2(this,extraout_EDX_02,'\x15');
        uVar7 = FUN_004072bd(this,extraout_EDX_03);
        uVar7 = (uVar7 & 0xff) * (uint)bVar3;
        local_1c = uVar7 / 10;
        uVar7 = uVar7 % 10;
      }
      iVar5 = FUN_00407a09(this,uVar7,'\x16');
      uVar7 = extraout_EDX_04;
      if (iVar5 != 0) {
        bVar3 = FUN_00407af2(this,extraout_EDX_04,'\x16');
        uVar7 = FUN_004072bd(this,extraout_EDX_05);
        uVar7 = (uVar7 & 0xff) * (uint)bVar3;
        local_14 = uVar7 / 10;
        uVar7 = uVar7 % 10;
      }
      iVar5 = FUN_00407a09(this,uVar7,'\x17');
      if (iVar5 != 0) {
        bVar3 = FUN_00407af2(this,extraout_EDX_06,'\x17');
        uVar7 = FUN_004072bd(this,extraout_EDX_07);
        local_8 = ((uVar7 & 0xff) * (uint)bVar3) / 10;
      }
    }
    if ((((local_c != 0) || (local_18 != 0)) || (local_1c != 0)) ||
       ((local_14 != 0 || (local_8 != 0)))) {
      FUN_0045503f(&DAT_004b4250,*(byte *)((int)param_1 + 6),*(byte *)((int)param_1 + 7));
      FUN_00450984(*(byte *)(param_1 + 1),0xff,-local_c,-local_18,local_1c,local_14,local_8,1);
    }
    param_1[4] = param_1[4] + local_c;
    param_1[5] = param_1[5] + local_18;
    iVar5 = 1;
    bVar3 = FUN_00406650((int)this);
    FUN_00408950(this,bVar3 + local_1c,iVar5);
    FUN_004082d6(this,0,local_14);
    FUN_004082d6(this,1,local_8);
  }
  return;
}

