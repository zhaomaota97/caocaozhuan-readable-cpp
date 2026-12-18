/* Ghidra pseudocode, not original source. Address: 00460863 */

void FUN_00460863(void)

{
  HWND pHVar1;
  int Y;
  int X;
  int cy;
  int cx;
  HWND hWndInsertAfter;
  tagRECT *ptVar2;
  UINT uFlags;
  tagRECT local_14;
  
  pHVar1 = GetDlgItem(DAT_004b7508,0x434);
  SetParent(DAT_004b5fd0,pHVar1);
  ptVar2 = &local_14;
  pHVar1 = GetDlgItem(DAT_004b7508,0x434);
  FUN_00461b6a(pHVar1,ptVar2);
  uFlags = 0xc;
  cy = DAT_004867fc + 2;
  cx = DAT_004867f8 + 2;
  Y = ((local_14.top + -2 + local_14.bottom) - DAT_004867fc) / 2;
  X = ((local_14.left + -2 + local_14.right) - DAT_004867f8) / 2;
  hWndInsertAfter = (HWND)0x0;
  pHVar1 = GetDlgItem(DAT_004b7508,0x434);
  SetWindowPos(pHVar1,hWndInsertAfter,X,Y,cx,cy,uFlags);
  MoveWindow(DAT_004b5fd0,0,0,DAT_004867f8,DAT_004867fc,0);
  ShowWindow(DAT_004b5fd0,5);
  return;
}

