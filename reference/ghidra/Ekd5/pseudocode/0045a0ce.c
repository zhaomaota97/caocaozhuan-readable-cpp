/* Ghidra pseudocode, not original source. Address: 0045a0ce */

void FUN_0045a0ce(int param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  int iVar6;
  byte local_14;
  byte local_10;
  
  if ((DAT_004b3d10 != 0) || (param_1 != 0)) {
    bVar5 = DAT_004b3d14;
    if ((int)(DAT_004b422c - 1) <= (int)(uint)DAT_004b3d14) {
      bVar5 = DAT_004b422c - 1;
    }
    bVar2 = DAT_004b3d15;
    if ((int)(DAT_004b422d - 1) <= (int)(uint)DAT_004b3d15) {
      bVar2 = DAT_004b422d - 1;
    }
    bVar3 = DAT_004b3d16;
    if ((int)(DAT_004b422c - 1) <= (int)(uint)DAT_004b3d16) {
      bVar3 = DAT_004b422c - 1;
    }
    bVar4 = DAT_004b3d17;
    if ((int)(DAT_004b422d - 1) <= (int)(uint)DAT_004b3d17) {
      bVar4 = DAT_004b422d - 1;
    }
    if ((bVar5 <= bVar3) && (bVar2 <= bVar4)) {
      local_10 = bVar5;
      if (2 < (int)((uint)bVar3 - (uint)bVar5)) {
        bVar1 = (byte)((int)((uint)bVar3 - (uint)bVar5) >> 0x1f);
        local_10 = (char)((int)((uint)bVar3 - (uint)bVar5) / 2) +
                   ((((byte)((uint)bVar3 - (uint)bVar5) ^ bVar1) - bVar1 & 1 ^ bVar1) - bVar1) +
                   bVar5;
      }
      local_14 = bVar2;
      if (2 < (int)((uint)bVar4 - (uint)bVar2)) {
        bVar1 = (byte)((int)((uint)bVar4 - (uint)bVar2) >> 0x1f);
        local_14 = (char)((int)((uint)bVar4 - (uint)bVar2) / 2) +
                   ((((byte)((uint)bVar4 - (uint)bVar2) ^ bVar1) - bVar1 & 1 ^ bVar1) - bVar1) +
                   bVar2;
      }
      FUN_0045503f(&DAT_004b4250,local_10,local_14);
      iVar6 = FUN_00451a93(0x4b4250);
      bVar1 = FUN_0047fad0(bVar5,(byte)(iVar6 / 0x30));
      iVar6 = FUN_00451aa4(0x4b4250);
      bVar2 = FUN_0047fad0(bVar2,(byte)(iVar6 / 0x30));
      iVar6 = FUN_00451a93(0x4b4250);
      bVar3 = FUN_0047fad0(bVar3,(byte)(iVar6 / 0x30));
      iVar6 = FUN_00451aa4(0x4b4250);
      bVar4 = FUN_0047fad0(bVar4,(byte)(iVar6 / 0x30));
      for (bVar5 = 0; bVar5 < 3; bVar5 = bVar5 + 1) {
        FUN_00451c2a(&DAT_004b4250,0x28);
        FUN_0045218f(&DAT_004b4250,bVar1,bVar2,((uint)bVar3 - (uint)bVar1) + 1,
                     ((uint)bVar4 - (uint)bVar2) + 1);
        FUN_00403340(&DAT_004b1b18,10);
        FUN_0042c4e0();
        FUN_00451cd8(0x4b4250);
        FUN_0045218f(&DAT_004b4250,bVar1,bVar2,((uint)bVar3 - (uint)bVar1) + 1,
                     ((uint)bVar4 - (uint)bVar2) + 1);
        FUN_00403340(&DAT_004b1b18,10);
        FUN_0042c4e0();
      }
    }
  }
  return;
}

