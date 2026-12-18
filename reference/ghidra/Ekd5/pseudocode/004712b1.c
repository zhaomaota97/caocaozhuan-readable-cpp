/* Ghidra pseudocode, not original source. Address: 004712b1 */

void __cdecl FUN_004712b1(HDC param_1,HWND param_2,COLORREF param_3,int param_4,LONG *param_5)

{
  int iVar1;
  HRGN hrgn;
  
  iVar1 = FUN_004710c8(param_1,param_2,param_3,(LONG *)0x0,param_4,param_5);
  if (iVar1 != 0) {
    hrgn = CreateRectRgn(0,0,0,0);
    SelectClipRgn(param_1,hrgn);
    DeleteObject(hrgn);
  }
  return;
}

