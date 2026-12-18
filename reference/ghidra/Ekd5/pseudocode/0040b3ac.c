/* Ghidra pseudocode, not original source. Address: 0040b3ac */

int __fastcall FUN_0040b3ac(int *param_1)

{
  undefined4 uVar1;
  LOGPALETTE *plpal;
  int iVar2;
  HPALETTE pHVar3;
  int local_18;
  char *local_14;
  int local_10;
  
  if (*param_1 != 0) {
    FUN_0040b518(param_1);
  }
  uVar1 = FUN_00480ff0(0);
  plpal = (LOGPALETTE *)FUN_00480fe0(0x404);
  FUN_00480ff0(uVar1);
  if (plpal != (LOGPALETTE *)0x0) {
    plpal->palVersion = 0x300;
    plpal->palNumEntries = 0x100;
    iVar2 = FUN_004096a0((HDC)0x0);
    if (iVar2 == 8) {
      for (local_10 = 0; local_10 < 0x100; local_10 = local_10 + 1) {
        plpal->palPalEntry[local_10].peRed = (BYTE)local_10;
        plpal->palPalEntry[local_10].peGreen = '\0';
        plpal->palPalEntry[local_10].peBlue = '\0';
        plpal->palPalEntry[local_10].peFlags = '\x02';
      }
    }
    else {
      local_14 = &DAT_00497770;
      for (local_18 = 0; local_18 < 0x100; local_18 = local_18 + 1) {
        plpal->palPalEntry[local_18].peBlue = *local_14 << 4;
        plpal->palPalEntry[local_18].peRed = local_14[1] << 4;
        plpal->palPalEntry[local_18].peGreen = local_14[2] << 4;
        local_14 = local_14 + 3;
        plpal->palPalEntry[local_18].peFlags = '\0';
      }
    }
    pHVar3 = CreatePalette(plpal);
    *param_1 = (int)pHVar3;
    FUN_00481020((undefined *)plpal);
  }
  return *param_1;
}

