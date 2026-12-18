/* Ghidra pseudocode, not original source. Address: 0047ef5f */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

UINT __cdecl FUN_0047ef5f(HWND param_1,uint param_2,HWND param_3,LPARAM param_4)

{
  code *pcVar1;
  HDC pHVar2;
  UINT UVar3;
  int iVar4;
  int *piVar5;
  undefined4 *puVar6;
  tagPAINTSTRUCT local_44;
  
  pcVar1 = DAT_004bc014;
  if (param_2 < 6) {
    if (param_2 == 5) {
      if (param_3 == (HWND)0x1) {
        DAT_004bc02c = 1;
      }
      else if ((param_3 == (HWND)0x0) && (DAT_004bc02c != 0)) {
        DAT_004bc02c = 0;
        FUN_0047ec82(DAT_004b75b8,DAT_004ba220,DAT_004b9e08);
      }
    }
    else if (param_2 == 2) {
      FUN_0047d107();
      PostQuitMessage(DAT_004b93b4);
      return 0;
    }
LAB_0047f1ec:
    UVar3 = DefWindowProcA(param_1,param_2,(WPARAM)param_3,param_4);
    return UVar3;
  }
  if (param_2 < 0x10) {
    if (param_2 != 0xf) {
      if (param_2 == 6) {
        if (DAT_004bc010 != (code *)0x0) {
          (*DAT_004bc010)(param_3 != (HWND)0x0);
        }
      }
      else if (param_2 == 7) {
        InvalidateRect(param_1,(RECT *)0x0,1);
        return 0;
      }
      goto LAB_0047f1ec;
    }
    pHVar2 = BeginPaint(param_1,&local_44);
    if (DAT_004b8bdc != (HPALETTE)0x0) {
      SelectPalette(pHVar2,DAT_004b8bdc,0);
      RealizePalette(pHVar2);
    }
    iVar4 = 0;
    if (0 < DAT_004bc028) {
      piVar5 = &DAT_004bbe80;
      do {
        if ((HWND)*piVar5 == param_1) break;
        iVar4 = iVar4 + 1;
        piVar5 = piVar5 + 1;
      } while (iVar4 < DAT_004bc028);
    }
    FUN_0047c966(iVar4,0,0,(&DAT_004b9220)[iVar4],(&DAT_004b9ae0)[iVar4]);
    EndPaint(param_1,&local_44);
  }
  else if (param_2 < 0x15) {
    DAT_004bc014 = pcVar1;
    if (param_2 != 0x14) {
      if (param_2 != 0x10) goto LAB_0047f1ec;
      if (DAT_004bc014 != (code *)0x0) {
        DAT_004bc014 = (code *)0x0;
        (*pcVar1)();
        DAT_004bc014 = pcVar1;
      }
    }
  }
  else if (param_2 < 0x101) {
    if (param_2 != 0x100) {
      if (param_2 == 0x7e) {
        FUN_0047c754(DAT_004b8bd8,DAT_004b9ad8);
      }
      goto LAB_0047f1ec;
    }
    FUN_0047f24b((ushort)param_3);
  }
  else {
    if (param_2 != 0x102) {
      if (param_2 == 0x201) {
        _DAT_004ba3b8 = _DAT_004ba3b8 | 1;
      }
      else if (param_2 == 0x202) {
        _DAT_004ba3b8 = _DAT_004ba3b8 & 0xfffffffe;
      }
      else if (param_2 == 0x204) {
        _DAT_004ba3b8 = _DAT_004ba3b8 | 2;
      }
      else if (param_2 == 0x205) {
        _DAT_004ba3b8 = _DAT_004ba3b8 & 0xfffffffd;
      }
      else if ((param_2 == 0x30f) || ((param_2 == 0x311 && (param_3 != param_1)))) {
        iVar4 = 0;
        if ((DAT_004b7db0 != 0) && (0 < DAT_004bc028)) {
          puVar6 = &DAT_004b9948;
          do {
            FUN_0047f402((HDC)*puVar6,0,0x100,(RGBQUAD *)&DAT_004b9548);
            iVar4 = iVar4 + 1;
            puVar6 = puVar6 + 1;
          } while (iVar4 < DAT_004bc028);
        }
        pHVar2 = GetDC(param_1);
        if (DAT_004b8bdc != (HPALETTE)0x0) {
          SelectPalette(pHVar2,DAT_004b8bdc,0);
        }
        UVar3 = RealizePalette(pHVar2);
        ReleaseDC(param_1,pHVar2);
        if (UVar3 != 0) {
          InvalidateRect(param_1,(RECT *)0x0,1);
          return UVar3;
        }
        return 0;
      }
      goto LAB_0047f1ec;
    }
    FUN_0047f210((byte)param_3);
  }
  return 0;
}

