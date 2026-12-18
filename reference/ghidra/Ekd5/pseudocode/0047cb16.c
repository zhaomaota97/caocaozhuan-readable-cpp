/* Ghidra pseudocode, not original source. Address: 0047cb16 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_0047cb16(void)

{
  int iVar1;
  HDC pHVar2;
  int iVar3;
  _OSVERSIONINFOA local_e0;
  undefined1 local_4c [64];
  int local_c;
  int *local_8;
  
  if (DAT_004b9948 == 0) {
    local_c = 0;
    if (0 < DAT_004bc028) {
      local_8 = &DAT_004b9220;
      do {
        iVar1 = local_c;
        iVar3 = (&DAT_004b9ae0)[local_c];
        *(undefined4 *)(&DAT_004b78f8 + local_c * 4) = 0;
        pHVar2 = FUN_0047ee63(local_c,*local_8,iVar3);
        (&DAT_004b9948)[iVar1] = (int)pHVar2;
        if (pHVar2 == (HDC)0x0) {
          return 0xffffffff;
        }
        SelectObject(pHVar2,(&DAT_004b7750)[iVar1]);
        local_c = local_c + 1;
        local_8 = local_8 + 1;
      } while (local_c < DAT_004bc028);
    }
    DAT_004ba21c = FUN_0047f3e6(DAT_004b7750);
    FUN_0047cd4f();
    iVar3 = 0;
    if (0 < DAT_004bc028) {
      local_8 = &DAT_004b9948;
      do {
        FUN_0047f402((HDC)*local_8,0,0x100,(RGBQUAD *)&DAT_004b9548);
        local_8 = local_8 + 1;
        iVar3 = iVar3 + 1;
      } while (iVar3 < DAT_004bc028);
    }
    DAT_004b9e04 = CreateFontA(-0x10,8,0,0,0,0,0,0,0x86,0,0,0,0,&DAT_0048eccc);
    DAT_004b75ae = 0xff;
    DAT_004b75ac = 0xff;
    DAT_004b75ad = 0xff;
    _DAT_004b7580 = 0x28;
    _DAT_004b7584 = 0x20;
    _DAT_004b7588 = 0x10;
    _DAT_004b758c = 1;
    _DAT_004b758e = 1;
    _DAT_004b7590 = 0;
    _DAT_004b7594 = 0;
    _DAT_004b7598 = 0;
    _DAT_004b759c = 0;
    _DAT_004b75a0 = 0;
    _DAT_004b75a4 = 0;
    DAT_004b75aa = 0;
    DAT_004b75a8 = 0;
    DAT_004b75a9 = 0;
    _memset(local_4c,0,0x40);
    pHVar2 = GetDC(DAT_004bbe80);
    DAT_004b78e0 = CreateCompatibleDC(pHVar2);
    DAT_004b9e00 = CreateDIBitmap(pHVar2,(BITMAPINFOHEADER *)&DAT_004b7580,4,local_4c,
                                  (BITMAPINFO *)&DAT_004b7580,0);
    DAT_004b7a88 = SelectObject(DAT_004b78e0,DAT_004b9e00);
    DAT_004ba3bc = SetMapMode(DAT_004b78e0,1);
    DAT_004ba218 = SelectObject(DAT_004b78e0,DAT_004b9e04);
    GetTextMetricsA(DAT_004b78e0,(LPTEXTMETRICA)&DAT_004bd0e0);
    ReleaseDC(DAT_004bbe80,pHVar2);
    local_e0.dwOSVersionInfoSize = 0x94;
    GetVersionExA(&local_e0);
    DAT_004b7db0 = (uint)(local_e0.dwPlatformId == 1);
    DAT_004bd044 = 0;
  }
  return 0;
}

