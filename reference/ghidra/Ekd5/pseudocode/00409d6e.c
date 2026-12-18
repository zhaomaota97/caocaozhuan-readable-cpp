/* Ghidra pseudocode, not original source. Address: 00409d6e */

undefined4 __thiscall FUN_00409d6e(void *this,HDC param_1)

{
  uint uVar1;
  undefined4 uVar2;
  LOGPALETTE *plpal;
  HPALETTE pHVar3;
  uint local_14;
  
  uVar1 = FUN_00409eec(this);
  if ((uVar1 & 0xffff) == 0) {
    if (param_1 != (HDC)0x0) {
      pHVar3 = CreateHalftonePalette(param_1);
      *(HPALETTE *)((int)this + 0xc) = pHVar3;
      if (*(int *)((int)this + 0xc) != 0) {
        return 1;
      }
    }
  }
  else {
    uVar2 = FUN_00480ff0(0);
    plpal = (LOGPALETTE *)FUN_00480fe0((uVar1 & 0xffff) * 4 + 4);
    FUN_00480ff0(uVar2);
    if (plpal != (LOGPALETTE *)0x0) {
      plpal->palVersion = 0x300;
      plpal->palNumEntries = (WORD)uVar1;
      local_14 = 0;
      while (local_14 < (uVar1 & 0xffff)) {
        plpal->palPalEntry[local_14].peRed = *(BYTE *)(*(int *)this + 0x2a + local_14 * 4);
        plpal->palPalEntry[local_14].peGreen = *(BYTE *)(*(int *)this + 0x29 + local_14 * 4);
        plpal->palPalEntry[local_14].peBlue = *(BYTE *)(*(int *)this + 0x28 + local_14 * 4);
        plpal->palPalEntry[local_14].peFlags = '\0';
        local_14 = (uint)(ushort)((short)local_14 + 1);
      }
      pHVar3 = CreatePalette(plpal);
      *(HPALETTE *)((int)this + 0xc) = pHVar3;
      FUN_00481020((undefined *)plpal);
      if (*(int *)((int)this + 0xc) != 0) {
        return 1;
      }
    }
  }
  return 0;
}

