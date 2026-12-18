/* Ghidra pseudocode, not original source. Address: 004790da */

void __cdecl FUN_004790da(int param_1)

{
  BOOL BVar1;
  
  if (DAT_0048e9a8 != -1) {
    if (param_1 != DAT_0048e9a8) {
      BVar1 = IsWindowVisible((HWND)(&DAT_004b6ba8)[DAT_0048e9a8]);
      if (BVar1 != 0) {
        CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
      }
    }
    ShowWindow((HWND)(&DAT_004b6ba8)[DAT_0048e9a8],0);
  }
  if (param_1 == -1) {
    param_1 = 0;
  }
  ShowWindow((HWND)(&DAT_004b6ba8)[param_1],5);
  DAT_0048e9a8 = param_1;
  return;
}

