/* Ghidra pseudocode, not original source. Address: 0047c966 */

void __cdecl FUN_0047c966(int param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  HDC hdc;
  tagPALETTEENTRY local_804 [256];
  tagPALETTEENTRY local_404 [256];
  
  if ((((DAT_004bc02c == 0) && (param_4 != 0)) && (param_5 != 0)) && ((&DAT_004b9948)[param_1] != 0)
     ) {
    if (DAT_004b7db0 == 0) {
      GetPaletteEntries(DAT_004b8bdc,0,0x100,local_804);
      iVar1 = 0;
      do {
        (&local_804[0x100].peRed)[iVar1] = (&local_804[0].peBlue)[iVar1];
        (&local_804[0x100].peBlue)[iVar1] = (&local_804[0].peRed)[iVar1];
        (&local_804[0x100].peGreen)[iVar1] = (&local_804[0].peGreen)[iVar1];
        (&local_804[0x100].peFlags)[iVar1] = '\0';
        iVar1 = iVar1 + 4;
      } while (iVar1 < 0x400);
      FUN_0047f402((HDC)(&DAT_004b9948)[param_1],0,0x100,(RGBQUAD *)(local_804 + 0x100));
    }
    if ((int)(&DAT_004b9220)[param_1] < param_4) {
      param_4 = (&DAT_004b9220)[param_1];
    }
    if ((int)(&DAT_004b9ae0)[param_1] < param_5) {
      param_5 = (&DAT_004b9ae0)[param_1];
    }
    hdc = GetDC((HWND)(&DAT_004bbe80)[param_1]);
    SelectPalette(hdc,DAT_004b8bdc,0);
    RealizePalette(hdc);
    FUN_0047f41b(hdc,param_2,param_3,param_4,param_5,(HDC)(&DAT_004b9948)[param_1],param_2,param_3);
    ReleaseDC((HWND)(&DAT_004bbe80)[param_1],hdc);
  }
  return;
}

