/* Ghidra pseudocode, not original source. Address: 0045d5a2 */

void __fastcall FUN_0045d5a2(int param_1)

{
  HWND pHVar1;
  tagRECT local_14;
  
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x560);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x564);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x565);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x566);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x567);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x568);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x569);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 0x88),0x56a);
  FUN_00461b6a(pHVar1,&local_14);
  InvalidateRect(*(HWND *)(param_1 + 0x88),&local_14,0);
  UpdateWindow(*(HWND *)(param_1 + 0x88));
  return;
}

