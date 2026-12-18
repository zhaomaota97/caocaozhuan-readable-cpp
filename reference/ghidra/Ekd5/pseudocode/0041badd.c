/* Ghidra pseudocode, not original source. Address: 0041badd */

undefined4 FUN_0041badd(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  byte bVar1;
  HWND pHVar2;
  LRESULT LVar3;
  UINT UVar4;
  WPARAM WVar5;
  LPARAM LVar6;
  
  if (param_2 < 0x111) {
    if (param_2 == 0x110) {
      FUN_0041bdb1(param_1);
      return 1;
    }
    if (param_2 != 0x2b) {
      return 0;
    }
    LVar6 = 0;
    WVar5 = 0;
    UVar4 = 0x147;
    pHVar2 = GetDlgItem(param_1,0x5d0);
    LVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
    bVar1 = FUN_0040af77(&DAT_00492e20,(byte)LVar3,0);
    FUN_00471fde(&param_4->unused,1,(LONG *)0x0);
    FUN_0040af77(&DAT_00492e20,bVar1,0);
  }
  else if (param_2 < 0x136) {
    if (param_2 == 0x135) {
      LVar6 = 0;
      WVar5 = 0;
      UVar4 = 0x147;
      pHVar2 = GetDlgItem(param_1,0x5d0);
      LVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
      bVar1 = FUN_0040af77(&DAT_00492e20,(byte)LVar3,0);
      FUN_00471981(param_3,param_4,1,(undefined4 *)0x0,(LONG *)0x0);
      FUN_0040af77(&DAT_00492e20,bVar1,0);
    }
    else {
      if (param_2 != 0x111) {
        return 0;
      }
      if (((uint)param_3 & 0xffff) == 1) {
        FUN_0041b92d(param_1);
        EndDialog(param_1,1);
      }
      if (((uint)param_3 & 0xffff) == 2) {
        EndDialog(param_1,1);
      }
      if ((((uint)param_3 & 0xffff) == 0x5d0) && ((uint)param_3 >> 0x10 == 9)) {
        InvalidateRect(param_1,(RECT *)0x0,1);
        UpdateWindow(param_1);
      }
    }
  }
  else if (param_2 < 0x310) {
    if (param_2 == 0x30f) {
      FUN_0047252b(param_1);
    }
    else if (param_2 == 0x136) {
      LVar6 = 0;
      WVar5 = 0;
      UVar4 = 0x147;
      pHVar2 = GetDlgItem(param_1,0x5d0);
      LVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
      bVar1 = FUN_0040af77(&DAT_00492e20,(byte)LVar3,0);
      FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
      FUN_0040af77(&DAT_00492e20,bVar1,0);
    }
    else {
      if (param_2 != 0x138) {
        return 0;
      }
      LVar6 = 0;
      WVar5 = 0;
      UVar4 = 0x147;
      pHVar2 = GetDlgItem(param_1,0x5d0);
      LVar3 = SendMessageA(pHVar2,UVar4,WVar5,LVar6);
      bVar1 = FUN_0040af77(&DAT_00492e20,(byte)LVar3,0);
      FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
      FUN_0040af77(&DAT_00492e20,bVar1,0);
    }
  }
  else {
    if (param_2 != 0x311) {
      return 0;
    }
    FUN_0047257e(param_1);
  }
  return 0;
}

