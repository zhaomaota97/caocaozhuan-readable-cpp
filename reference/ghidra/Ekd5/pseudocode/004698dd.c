/* Ghidra pseudocode, not original source. Address: 004698dd */

void __thiscall FUN_004698dd(void *this,int param_1)

{
  HWND pHVar1;
  LRESULT LVar2;
  LRESULT LVar3;
  int bEnable;
  BOOL BVar4;
  int local_8;
  
  for (local_8 = 0; local_8 < 0x32; local_8 = local_8 + 1) {
    bEnable = param_1;
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),*(int *)(&DAT_00486998 + local_8 * 4));
    EnableWindow(pHVar1,bEnable);
  }
  if (param_1 == 0) {
    ShowWindow(DAT_004b600c,0);
    BVar4 = 0;
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x403);
    EnableWindow(pHVar1,BVar4);
    BVar4 = 0;
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x404);
    EnableWindow(pHVar1,BVar4);
  }
  else {
    ShowWindow(DAT_004b600c,5);
    FUN_00469a5e((int)this);
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x44a);
    LVar2 = SendMessageA(pHVar1,0x147,0,0);
    LVar3 = SendMessageA(pHVar1,0x146,0,0);
    if (LVar2 < 1) {
      BVar4 = 0;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x403);
      EnableWindow(pHVar1,BVar4);
    }
    else {
      BVar4 = 1;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x403);
      EnableWindow(pHVar1,BVar4);
    }
    if (LVar2 < LVar3 + -1) {
      BVar4 = 1;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x404);
      EnableWindow(pHVar1,BVar4);
    }
    else {
      BVar4 = 0;
      pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),0x404);
      EnableWindow(pHVar1,BVar4);
    }
  }
  return;
}

