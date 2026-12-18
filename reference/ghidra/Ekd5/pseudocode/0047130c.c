/* Ghidra pseudocode, not original source. Address: 0047130c */

void __cdecl
FUN_0047130c(HDC param_1,LPSTR param_2,int param_3,LPRECT param_4,UINT param_5,COLORREF param_6,
            COLORREF param_7,LPDRAWTEXTPARAMS param_8)

{
  COLORREF color;
  
  SetBkMode(param_1,1);
  color = GetTextColor(param_1);
  if (param_7 != 0xffffffff) {
    param_4->top = param_4->top + 1;
    param_4->bottom = param_4->bottom + 1;
    param_4->right = param_4->right + 1;
    param_4->left = param_4->left + 1;
    SetTextColor(param_1,param_7);
    DrawTextExA(param_1,param_2,param_3,param_4,param_5,param_8);
    param_4->top = param_4->top + -1;
    param_4->bottom = param_4->bottom + -1;
    param_4->right = param_4->right + -1;
    param_4->left = param_4->left + -1;
  }
  SetTextColor(param_1,param_6);
  DrawTextExA(param_1,param_2,param_3,param_4,param_5,param_8);
  SetTextColor(param_1,color);
  return;
}

