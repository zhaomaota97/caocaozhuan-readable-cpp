/* Ghidra pseudocode, not original source. Address: 0041626a */

/* WARNING: Removing unreachable block (ram,0x00416279) */

undefined4 FUN_0041626a(void)

{
  char cVar1;
  int *this;
  int iVar2;
  byte bVar3;
  undefined4 extraout_EDX;
  undefined8 uVar4;
  
  for (bVar3 = 0; bVar3 < 0x73; bVar3 = bVar3 + 1) {
    this = (int *)(&DAT_004b2c50 + (uint)bVar3 * 0x24);
    cVar1 = FUN_00418c90((int)this);
    if (cVar1 == '\x02') {
      FUN_00406690(this,6);
      FUN_00418da0(this,0x1e);
      iVar2 = FUN_0045f670(this);
      uVar4 = FUN_0040721b(&DAT_004a1b68 + iVar2 * 0x48,extraout_EDX);
      FUN_0043f6cd(this,(int)((ulonglong)uVar4 >> 0x20),(uint)uVar4);
    }
  }
  FUN_00453b13(&DAT_004b4250);
  FUN_0044a88a(0x4b3d08);
  return 1;
}

