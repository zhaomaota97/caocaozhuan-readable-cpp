/* Ghidra pseudocode, not original source. Address: 00444eea */

void __thiscall FUN_00444eea(void *this,int param_1,int param_2)

{
  undefined4 uVar1;
  undefined1 *puVar2;
  int iVar3;
  byte *pbVar4;
  int iVar5;
  byte *local_128;
  uint local_120;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004854f0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_118);
  local_8 = 0;
  uVar1 = FUN_0043fc48(*(int **)(param_1 + 4));
  local_14 = CONCAT31(local_14._1_3_,(char)uVar1);
  FUN_0041fb35(local_118,(uint *)s_UNIT_SPC_E5_0048bbd0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar2);
  FUN_004192c5(local_118);
  iVar3 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  local_128 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
  FUN_004745fe(&DAT_004b69b8,0x15);
  for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
    if (local_120 == 3) {
      FUN_0041ee53(0x30,0x30,(int)(pbVar4 + 0x1200),(int)local_128);
    }
    else if (local_120 == 2) {
      local_128 = pbVar4 + 0x900;
    }
    else {
      local_128 = pbVar4;
      if (local_120 == 1) {
        local_128 = pbVar4 + 0x1200;
      }
    }
    FUN_00430a76(local_128,iVar3 + local_120 * 0x4000,0x30,0x30);
  }
  local_128 = pbVar4 + 0x2400;
  FUN_00430a76(local_128,iVar3 + local_120 * 0x4000,0x30,0x30);
  for (local_120 = 0; local_120 < 0x11; local_120 = local_120 + 1) {
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar3 + (local_120 % 4) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,4);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
               (byte *)(iVar3 + 0x10000),param_1);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  for (local_120 = 0; local_120 < 9; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -8;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar3 + (local_120 % 4) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,4);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
               (byte *)(iVar3 + 0x10000),param_1);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  for (local_120 = 0; local_120 < 9; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 8;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar3 + (local_120 % 4) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,4);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,4);
  FUN_0042c4e0();
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
               (byte *)(iVar3 + 0x10000),param_1);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  iVar5 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300,0,4);
  for (local_120 = 0; local_120 < 3; local_120 = local_120 + 1) {
    if (local_120 < 2) {
      FUN_00430a76((byte *)(iVar5 + (local_120 + 4) * 0x900),iVar3 + local_120 * 0x4000,0x30,0x30);
    }
    else {
      FUN_00430a76((byte *)(iVar5 + 0x5100),iVar3 + local_120 * 0x4000,0x30,0x30);
    }
  }
  for (local_120 = 0; local_120 < 8; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 0x10;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar3 + (local_120 % 2) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,2);
    FUN_0042c4e0();
  }
  FUN_0041e5db();
  FUN_00443aed(this,param_2,1);
  FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
               (byte *)(iVar3 + 0x8000),param_1);
  FUN_0041e5f6();
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -8;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                 (byte *)(iVar3 + 0x8000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,8);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  FUN_0041fb35(local_118,(uint *)s_UNIT_ATK_E5_0048bbc0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  FUN_0041fc89(local_118,local_14 & 0xff,puVar2);
  FUN_004192c5(local_118);
  iVar5 = FUN_0047fa40(&DAT_004ae4c8,0x37800,0,4);
  for (local_120 = 0; local_120 < 4; local_120 = local_120 + 1) {
    if (local_120 == 3) {
      FUN_0041ee53(0x40,0x40,iVar5 + 0xb000,(int)local_128);
    }
    else if (local_120 == 2) {
      local_128 = (byte *)(iVar5 + 0x7000);
    }
    else if (local_120 == 1) {
      local_128 = (byte *)(iVar5 + 0xb000);
    }
    else {
      local_128 = (byte *)(iVar5 + 0x3000);
    }
    FUN_00430a76(local_128,iVar3 + local_120 * 0x4000,0x40,0x40);
  }
  for (local_120 = 0; local_120 < 0x14; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + -4;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                 (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,
                 (byte *)(iVar3 + (local_120 % 4) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,2);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  for (local_120 = 0; local_120 < 0x12; local_120 = local_120 + 1) {
    *(int *)(param_1 + 0x20) = *(int *)(param_1 + 0x20) + 4;
    FUN_0041e5db();
    FUN_00443aed(this,param_2,1);
    FUN_00443c1d(this,(byte *)(*(int *)(param_1 + 0x20) + -0x10),
                 (HGLOBAL)(*(int *)((int)this + 0x80) + -0x10),0x80,0x80,
                 (byte *)(iVar3 + (local_120 % 4) * 0x4000),param_1);
    FUN_0041e5f6();
    FUN_00403340(&DAT_004b1b18,2);
    FUN_0042c4e0();
  }
  FUN_00403340(&DAT_004b1b18,0x28);
  FUN_0042c4e0();
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

