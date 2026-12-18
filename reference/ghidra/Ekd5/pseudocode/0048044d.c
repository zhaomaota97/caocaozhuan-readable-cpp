/* Ghidra pseudocode, not original source. Address: 0048044d */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_0048044d(void)

{
  int iVar1;
  int iVar2;
  
  DAT_004bcbf8 = 6;
  iVar1 = FUN_0047cb16();
  if (iVar1 == 0) {
    FUN_00480638();
    DAT_004bcbf8 = DAT_004bcbf8 | 0x800;
  }
  iVar1 = FUN_00480619();
  if (iVar1 != 0) {
    DAT_004bcbf8 = DAT_004bcbf8 | 0x400;
  }
  iVar1 = FUN_0047cb16();
  if (iVar1 == 0) {
    DAT_004bcbf8 = DAT_004bcbf8 | 0x200;
  }
  iVar1 = FUN_0047f961();
  if (iVar1 != 0) {
    DAT_004bcbf8 = DAT_004bcbf8 | 0x1000;
  }
  DAT_004bcbf8 = DAT_004bcbf8 | 0x10;
  DAT_004bcbc0 = 0;
  iVar1 = 1;
  do {
    iVar2 = FUN_004805c9();
    if ((DAT_004bcbc0 == 0) && (iVar2 == 0)) {
      DAT_004bcbc0 = iVar1;
    }
    (&DAT_004bcbd0)[iVar1] = (char)iVar2;
    iVar1 = iVar1 + 1;
  } while (iVar1 < 0x1b);
  iVar1 = FUN_004805a0();
  DAT_004bcbd0 = (&DAT_004bcbd0)[iVar1];
  DAT_004bcbf0 = 0;
  DAT_004bcbc8 = FUN_00480ff0(FUN_00480580);
  _DAT_004bcbec = 0;
  _DAT_004bcbf4 = 0;
  iVar1 = FUN_00480612();
  if (iVar1 != 0) {
    DAT_004bcbf8 = DAT_004bcbf8 | 0x2000;
  }
  return (bool)('\x01' - ((DAT_004bcbf8 & 0xe00) != 0xe00));
}

