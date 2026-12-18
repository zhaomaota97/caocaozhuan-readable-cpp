/* Ghidra pseudocode, not original source. Address: 0047e867 */

void __cdecl FUN_0047e867(undefined4 *param_1,UINT param_2,char *param_3)

{
  undefined4 uVar1;
  int iVar2;
  HDC hdc;
  char cVar3;
  char *pcVar4;
  int iVar5;
  char *pcVar6;
  undefined4 *iStartIndex;
  
  iVar5 = DAT_004bd044;
  iStartIndex = param_1;
  if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
    iStartIndex = param_1 + 4;
  }
  pcVar6 = param_3;
  if ((int)iStartIndex < 10) {
    pcVar6 = param_3 + (10 - (int)iStartIndex);
    param_2 = (param_2 - 10) + (int)iStartIndex;
    iStartIndex = (undefined4 *)0xa;
  }
  if (0xf5 < (int)(param_2 + (int)iStartIndex)) {
    param_2 = 0xf6 - (int)iStartIndex;
  }
  if ((int)iStartIndex < (int)(param_2 + (int)iStartIndex)) {
    pcVar4 = &DAT_004b954a + (int)iStartIndex * 4;
    param_1 = iStartIndex;
    param_3 = &DAT_004b9e11 + (int)iStartIndex * 4;
    do {
      uVar1 = (&DAT_004ba228)[iVar5];
      cVar3 = *pcVar6 << ((byte)uVar1 & 0x1f);
      iVar2 = (int)param_1 * 4;
      (&DAT_004b9548)[iVar2] = cVar3;
      (&DAT_004b9e12)[iVar2] = cVar3;
      cVar3 = pcVar6[1] << ((byte)uVar1 & 0x1f);
      uVar1 = (&DAT_004ba228)[iVar5];
      *pcVar4 = cVar3;
      (&DAT_004b9e10)[iVar2] = cVar3;
      pcVar4 = pcVar4 + 4;
      cVar3 = pcVar6[2] << ((byte)uVar1 & 0x1f);
      pcVar6 = pcVar6 + 3;
      param_1 = (undefined4 *)((int)param_1 + 1);
      (&DAT_004b9549)[iVar2] = cVar3;
      *param_3 = cVar3;
      param_3 = param_3 + 4;
    } while ((int)param_1 < (int)(param_2 + (int)iStartIndex));
  }
  if (DAT_004b7db0 == 0) {
    SelectPalette((HDC)(&DAT_004b9948)[iVar5],DAT_004b8bdc,0);
    RealizePalette((HDC)(&DAT_004b9948)[DAT_004bd044]);
  }
  else {
    iVar5 = 0;
    if (0 < DAT_004bc028) {
      param_1 = &DAT_004b9948;
      do {
        FUN_0047f402((HDC)*param_1,0,0x100,(RGBQUAD *)&DAT_004b9548);
        param_1 = param_1 + 1;
        iVar5 = iVar5 + 1;
      } while (iVar5 < DAT_004bc028);
    }
  }
  AnimatePalette(DAT_004b8bdc,(UINT)iStartIndex,param_2,
                 (PALETTEENTRY *)(&DAT_004b9e10 + (int)iStartIndex * 4));
  hdc = GetDC((HWND)0x0);
  if (hdc != (HDC)0x0) {
    iVar5 = GetDeviceCaps(hdc,0xc);
    if (8 < iVar5) {
      FUN_0047c966(DAT_004bd044,0,0,(&DAT_004b9220)[DAT_004bd044],(&DAT_004b9ae0)[DAT_004bd044]);
    }
    ReleaseDC((HWND)0x0,hdc);
  }
  return;
}

