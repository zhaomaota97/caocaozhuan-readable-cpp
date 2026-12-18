/* Ghidra pseudocode, not original source. Address: 0046a118 */

bool __thiscall FUN_0046a118(void *this,int param_1,int param_2)

{
  HWND hWnd;
  HDC hdc;
  int iVar1;
  tagRECT *lpRect;
  int nDenominator;
  tagRECT local_14;
  
  if (param_1 == 0x44a) {
    lpRect = &local_14;
    hWnd = GetDlgItem(*(HWND *)((int)this + 4),0x44a);
    GetClientRect(hWnd,lpRect);
    *(LONG *)(param_2 + 0xc) = local_14.right - local_14.left;
    hdc = GetDC(*(HWND *)((int)this + 4));
    nDenominator = 0x48;
    iVar1 = GetDeviceCaps(hdc,0x5a);
    iVar1 = MulDiv(9,iVar1,nDenominator);
    *(int *)(param_2 + 0x10) = iVar1 + 2;
    ReleaseDC(*(HWND *)((int)this + 4),hdc);
  }
  return param_1 == 0x44a;
}

