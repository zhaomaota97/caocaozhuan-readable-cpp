/* Ghidra pseudocode, not original source. Address: 0046436d */

void __fastcall FUN_0046436d(int param_1)

{
  HDC hdc;
  int iVar1;
  HIMAGELIST lParam;
  int nDenominator;
  UINT flags;
  int cInitial;
  int cGrow;
  
  hdc = GetDC(*(HWND *)(param_1 + 0x10));
  cGrow = 0;
  cInitial = 0;
  flags = 0;
  nDenominator = 0x48;
  iVar1 = GetDeviceCaps(hdc,0x5a);
  iVar1 = MulDiv(9,iVar1,nDenominator);
  lParam = ImageList_Create(1,iVar1 + 1,flags,cInitial,cGrow);
  SendMessageA(*(HWND *)(param_1 + 0x10),0x1003,1,(LPARAM)lParam);
  ReleaseDC(*(HWND *)(param_1 + 0x10),hdc);
  return;
}

