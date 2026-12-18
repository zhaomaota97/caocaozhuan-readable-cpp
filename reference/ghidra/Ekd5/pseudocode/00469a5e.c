/* Ghidra pseudocode, not original source. Address: 00469a5e */

void __fastcall FUN_00469a5e(int param_1)

{
  HWND pHVar1;
  tagRECT *ptVar2;
  tagRECT local_14;
  
  ptVar2 = &local_14;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x58e);
  FUN_00461b6a(pHVar1,ptVar2);
  InvalidateRect(*(HWND *)(param_1 + 4),&local_14,0);
  ptVar2 = &local_14;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x58f);
  FUN_00461b6a(pHVar1,ptVar2);
  InvalidateRect(*(HWND *)(param_1 + 4),&local_14,0);
  UpdateWindow(*(HWND *)(param_1 + 4));
  return;
}

