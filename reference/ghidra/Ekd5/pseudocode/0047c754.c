/* Ghidra pseudocode, not original source. Address: 0047c754 */

void __cdecl FUN_0047c754(int param_1,int param_2)

{
  int iVar1;
  HDC hdc;
  UINT UVar2;
  int iVar3;
  undefined4 *local_8;
  
  iVar3 = 0;
  if (DAT_004b8bdc != (HPALETTE)0x0) {
    DeleteObject(DAT_004b8bdc);
    FUN_0047f56c();
    DAT_004b8bdc = (HPALETTE)FUN_0047f445(param_1,param_2,0x4b9548);
    GetPaletteEntries(DAT_004b8bdc,0,0x100,(LPPALETTEENTRY)&DAT_004b9e10);
    iVar1 = 0;
    do {
      (&DAT_004b9548)[iVar1] = (&DAT_004b9e12)[iVar1];
      (&DAT_004b954a)[iVar1] = (&DAT_004b9e10)[iVar1];
      (&DAT_004b9549)[iVar1] = (&DAT_004b9e11)[iVar1];
      iVar1 = iVar1 + 4;
    } while (iVar1 < 0x400);
    if ((DAT_004b7db0 != 0) && (0 < DAT_004bc028)) {
      local_8 = &DAT_004b9948;
      do {
        FUN_0047f402((HDC)*local_8,0,0x100,(RGBQUAD *)&DAT_004b9548);
        local_8 = local_8 + 1;
        iVar3 = iVar3 + 1;
      } while (iVar3 < DAT_004bc028);
    }
    hdc = GetDC((HWND)(&DAT_004bbe80)[DAT_004bd044]);
    SelectPalette(hdc,DAT_004b8bdc,0);
    UVar2 = RealizePalette(hdc);
    if (UVar2 != 0) {
      InvalidateRect((HWND)(&DAT_004bbe80)[DAT_004bd044],(RECT *)0x0,1);
      UpdateWindow((HWND)(&DAT_004bbe80)[DAT_004bd044]);
    }
    ReleaseDC((HWND)(&DAT_004bbe80)[DAT_004bd044],hdc);
    DAT_004b8bd8 = param_1;
    DAT_004b9ad8 = param_2;
  }
  return;
}

