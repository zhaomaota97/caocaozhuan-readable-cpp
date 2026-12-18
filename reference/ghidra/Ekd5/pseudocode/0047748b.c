/* Ghidra pseudocode, not original source. Address: 0047748b */

void __cdecl FUN_0047748b(HWND param_1,byte *param_2)

{
  byte bVar1;
  HWND pHVar2;
  RECT *pRVar3;
  HRGN pHVar4;
  UINT UVar5;
  
  bVar1 = FUN_0047733c(param_1);
  if (bVar1 != *param_2) {
    if (*param_2 < 3) {
      UVar5 = 5;
      pHVar4 = (HRGN)0x0;
      pRVar3 = (RECT *)0x0;
      pHVar2 = GetDlgItem(param_1,*(int *)(&DAT_00487608 + (uint)*param_2 * 4));
      RedrawWindow(pHVar2,pRVar3,pHVar4,UVar5);
    }
    if (bVar1 < 3) {
      UVar5 = 5;
      pHVar4 = (HRGN)0x0;
      pRVar3 = (RECT *)0x0;
      pHVar2 = GetDlgItem(param_1,*(int *)(&DAT_00487608 + (uint)bVar1 * 4));
      RedrawWindow(pHVar2,pRVar3,pHVar4,UVar5);
    }
    else {
      pHVar2 = GetCapture();
      if (pHVar2 == param_1) {
        ReleaseCapture();
      }
    }
    *param_2 = bVar1;
  }
  return;
}

