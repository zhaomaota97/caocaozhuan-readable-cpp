/* Ghidra pseudocode, not original source. Address: 00445943 */

void __thiscall FUN_00445943(void *this,int param_1,int param_2)

{
  int iVar1;
  int iVar2;
  int iVar3;
  byte *pbVar4;
  int local_24;
  int local_20;
  int local_14;
  uint local_10;
  uint local_c;
  
  FUN_004745fe(&DAT_004b69b8,0x14);
  iVar2 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
  iVar3 = FUN_0047fa40(&DAT_004aab80,(uint)*(byte *)(param_1 + 0xd) * 0x6300,0,4);
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    FUN_00430a76((byte *)(iVar3 + local_c * 0x900),iVar2 + local_c * 0x4000,0x30,0x30);
  }
  FUN_00403340(&DAT_004b1b18,0x14);
  FUN_0042c4e0();
  local_14 = iVar2;
  for (local_c = 0; iVar1 = local_14, local_c < 4; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < 6; local_10 = local_10 + 1) {
      FUN_0041e5db();
      FUN_00443aed(this,param_2,1);
      FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                   (byte *)(local_14 + (local_10 % 2) * 0x4000),param_1);
      FUN_0041e5f6();
      if ((local_10 == 0) || (2 < local_10)) {
        FUN_00403340(&DAT_004b1b18,4);
      }
      else {
        FUN_00403340(&DAT_004b1b18,8);
      }
      FUN_0042c4e0();
    }
    local_20 = iVar2 + 0x8000;
    if (local_c % 2 != 0) {
      local_20 = iVar2;
    }
    local_14 = local_20;
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
  }
  pbVar4 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x43800,0,4);
  for (local_c = 0; local_c < 4; local_c = local_c + 1) {
    if (local_c < 2) {
      FUN_00430a76((byte *)(iVar3 + (local_c + 4) * 0x900),local_14 + local_c * 0x4000,0x30,0x30);
    }
    else {
      FUN_0041ee53(0x30,0x30,iVar3 + (local_c + 2) * 0x900,(int)pbVar4);
      FUN_00430a76(pbVar4,local_14 + local_c * 0x4000,0x30,0x30);
    }
  }
  iVar2 = local_14 + 0x8000;
  for (local_c = 0; local_c < 2; local_c = local_c + 1) {
    for (local_10 = 0; local_10 < 6; local_10 = local_10 + 1) {
      FUN_0041e5db();
      FUN_00443aed(this,param_2,1);
      FUN_00443c1d(this,*(byte **)(param_1 + 0x20),*(HGLOBAL *)((int)this + 0x80),0x60,0x60,
                   (byte *)(local_14 + (local_10 % 2) * 0x4000),param_1);
      FUN_0041e5f6();
      if ((local_10 == 0) || (2 < local_10)) {
        FUN_00403340(&DAT_004b1b18,4);
      }
      else {
        FUN_00403340(&DAT_004b1b18,8);
      }
      FUN_0042c4e0();
    }
    local_24 = iVar2;
    if (local_c % 2 != 0) {
      local_24 = iVar1;
    }
    local_14 = local_24;
    FUN_00403340(&DAT_004b1b18,10);
    FUN_0042c4e0();
  }
  return;
}

