/* Ghidra pseudocode, not original source. Address: 0047f56c */

void FUN_0047f56c(void)

{
  BYTE *pBVar1;
  HDC hdc;
  HPALETTE pHVar2;
  int iVar3;
  int iVar4;
  PALETTEENTRY *pPVar5;
  LOGPALETTE local_40c [128];
  HPALETTE local_8;
  
  iVar4 = 0x100;
  local_40c[0].palVersion = 0x300;
  local_40c[0].palNumEntries = 0x100;
  pPVar5 = local_40c[0].palPalEntry;
  for (iVar3 = 0x100; iVar3 != 0; iVar3 = iVar3 + -1) {
    pPVar5->peRed = '\0';
    pPVar5->peGreen = '\0';
    pPVar5->peBlue = '\0';
    pPVar5->peFlags = '\0';
    pPVar5 = pPVar5 + 1;
  }
  pBVar1 = &local_40c[0].palPalEntry[0].peGreen;
  do {
    ((PALETTEENTRY *)(pBVar1 + -1))->peRed = '\0';
    *pBVar1 = '\0';
    pBVar1[1] = '\0';
    pBVar1[2] = '\x04';
    pBVar1 = pBVar1 + 4;
    iVar4 = iVar4 + -1;
  } while (iVar4 != 0);
  hdc = GetDC((HWND)0x0);
  pHVar2 = CreatePalette(local_40c);
  local_8 = SelectPalette(hdc,pHVar2,0);
  RealizePalette(hdc);
  pHVar2 = SelectPalette(hdc,local_8,0);
  DeleteObject(pHVar2);
  ReleaseDC((HWND)0x0,hdc);
  return;
}

