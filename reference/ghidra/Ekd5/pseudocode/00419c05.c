/* Ghidra pseudocode, not original source. Address: 00419c05 */

undefined4 __fastcall
FUN_00419c05(undefined4 param_1,undefined4 param_2,HWND param_3,uint param_4,HDC param_5,
            HWND param_6)

{
  bool bVar1;
  HWND pHVar2;
  undefined3 extraout_var;
  int iVar3;
  int Y;
  UINT Msg;
  int nWidth;
  WPARAM wParam;
  int nHeight;
  LONG dwNewLong;
  HGDIOBJ lParam;
  BOOL bRepaint;
  
  if (param_4 < 6) {
    if (param_4 == 5) {
      bRepaint = 0;
      nHeight = 0x30;
      nWidth = 0x30;
      Y = 1;
      iVar3 = 1;
      pHVar2 = GetDlgItem(param_3,0x56b);
      MoveWindow(pHVar2,iVar3,Y,nWidth,nHeight,bRepaint);
    }
    else if (param_4 == 2) {
      DeleteObject(DAT_00496f34);
    }
  }
  else if (param_4 == 0x110) {
    iVar3 = -0xc;
    dwNewLong = DAT_00497ff0;
    pHVar2 = GetDlgItem(param_3,0x56b);
    SetClassLongA(pHVar2,iVar3,dwNewLong);
    DAT_00496f34 = (HGDIOBJ)FUN_004196cc(0x155);
    wParam = 0;
    Msg = 0xf7;
    lParam = DAT_00496f34;
    pHVar2 = GetDlgItem(param_3,0x56b);
    SendMessageA(pHVar2,Msg,wParam,(LPARAM)lParam);
  }
  else if (param_4 == 0x111) {
    FUN_0041973c(DAT_00496f34,param_2,3,DAT_00496f34,(uint)param_5);
  }
  else if ((param_4 == 0x135) &&
          (bVar1 = FUN_0041a028(&DAT_00496f38,3), CONCAT31(extraout_var,bVar1) != 0)) {
    FUN_00471981(param_5,param_6,1,(undefined4 *)0x0,(LONG *)0x0);
  }
  return 0;
}

