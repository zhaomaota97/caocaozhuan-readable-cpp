/* Ghidra pseudocode, not original source. Address: 100010a0 */


void __cdecl FUN_100010a0(HWND param_1)

{
  HMENU pHVar1;
  undefined4 uVar2;
  int iVar3;
  HMENU pHVar4;
  UINT UVar5;
  BOOL BVar6;
  int nPos;
  
  pHVar1 = GetMenu(param_1);
  if (pHVar1 != (HMENU)0x0) {
    uVar2 = FUN_100019a0(pHVar1,0x7e80);
    if ((char)uVar2 == '\0') {
      pHVar4 = CreatePopupMenu();
      if (pHVar4 != (HMENU)0x0) {
        AppendMenuW(pHVar4,0,0x7e80,L"1x");
        AppendMenuW(pHVar4,0,0x7e81,L"2x");
        AppendMenuW(pHVar4,0,0x7e82,L"3x");
        AppendMenuW(pHVar4,0,0x7e83,L"5x");
        FUN_10001050(pHVar4);
        BVar6 = AppendMenuW(pHVar1,0x10,(UINT_PTR)pHVar4,L"倍速");
        if (BVar6 == 0) {
          DestroyMenu(pHVar4);
        }
        else {
          DrawMenuBar(param_1);
        }
      }
    }
    else {
      iVar3 = GetMenuItemCount(pHVar1);
      nPos = 0;
      if (0 < iVar3) {
        do {
          pHVar4 = GetSubMenu(pHVar1,nPos);
          if ((pHVar4 != (HMENU)0x0) && (UVar5 = GetMenuState(pHVar4,0x7e80,0), UVar5 != 0xffffffff)
             ) {
            FUN_10001050(pHVar4);
            break;
          }
          nPos = nPos + 1;
        } while (nPos < iVar3);
      }
    }
  }
  pHVar1 = GetMenu(param_1);
  if (((pHVar1 != (HMENU)0x0) && (uVar2 = FUN_100019a0(pHVar1,0x7e90), (char)uVar2 == '\0')) &&
     (pHVar4 = CreatePopupMenu(), pHVar4 != (HMENU)0x0)) {
    BVar6 = AppendMenuW(pHVar4,0,0x7e90,L"编辑兵种攻击范围...");
    if ((BVar6 != 0) && (BVar6 = AppendMenuW(pHVar1,0x10,(UINT_PTR)pHVar4,L"编辑器"), BVar6 != 0)
       ) {
      DrawMenuBar(param_1);
      return;
    }
    DestroyMenu(pHVar4);
  }
  return;
}

