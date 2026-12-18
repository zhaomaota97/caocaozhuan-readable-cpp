/* Ghidra pseudocode, not original source. Address: 0047f445 */

void __cdecl FUN_0047f445(int param_1,int param_2,int param_3)

{
  int iVar1;
  BYTE *pBVar2;
  undefined1 *puVar3;
  int iVar4;
  int iVar5;
  PALETTEENTRY *pPVar6;
  LOGPALETTE local_40c [128];
  HDC local_8;
  
  local_40c[0].palVersion = 0x300;
  local_40c[0].palNumEntries = 0x100;
  pPVar6 = local_40c[0].palPalEntry;
  for (iVar4 = 0x100; iVar4 != 0; iVar4 = iVar4 + -1) {
    pPVar6->peRed = '\0';
    pPVar6->peGreen = '\0';
    pPVar6->peBlue = '\0';
    pPVar6->peFlags = '\0';
    pPVar6 = pPVar6 + 1;
  }
  local_8 = GetDC((HWND)0x0);
  iVar4 = param_2 + -1 + param_1;
  iVar1 = GetDeviceCaps(local_8,0x18);
  iVar1 = iVar1 / 2;
  GetSystemPaletteEntries(local_8,0,0x100,local_40c[0].palPalEntry);
  if (param_1 < iVar1) {
    param_1 = iVar1;
  }
  if (0xff - iVar1 < iVar4) {
    iVar4 = 0xff - iVar1;
  }
  iVar1 = 0;
  if (0 < param_1) {
    pBVar2 = &local_40c[0].palPalEntry[0].peFlags;
    iVar5 = param_1;
    do {
      *pBVar2 = '\0';
      pBVar2 = pBVar2 + 4;
      iVar5 = iVar5 + -1;
      iVar1 = param_1;
    } while (iVar5 != 0);
  }
  if (iVar1 <= iVar4) {
    param_1 = (iVar4 - iVar1) + 1;
    puVar3 = (undefined1 *)(param_3 + 1 + iVar1 * 4);
    iVar1 = iVar1 + param_1;
    do {
      puVar3[(int)local_40c + (3 - param_3)] = puVar3[1];
      puVar3[(int)local_40c + (4 - param_3)] = *puVar3;
      puVar3[(int)local_40c + (5 - param_3)] = puVar3[-1];
      puVar3[(int)local_40c + (6 - param_3)] = 1;
      puVar3 = puVar3 + 4;
      param_1 = param_1 + -1;
    } while (param_1 != 0);
  }
  if (iVar1 < 0x100) {
    pBVar2 = &local_40c[0].palPalEntry[iVar1].peFlags;
    iVar1 = 0x100 - iVar1;
    do {
      *pBVar2 = '\0';
      pBVar2 = pBVar2 + 4;
      iVar1 = iVar1 + -1;
    } while (iVar1 != 0);
  }
  ReleaseDC((HWND)0x0,local_8);
  CreatePalette(local_40c);
  return;
}

