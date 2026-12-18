/* Ghidra pseudocode, not original source. Address: 0046edba */

void __thiscall FUN_0046edba(void *this,char param_1)

{
  HWND pHVar1;
  BOOL BVar2;
  int iVar3;
  
  if (param_1 == '\0') {
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x68);
    BVar2 = IsWindowVisible(pHVar1);
    if (BVar2 != 0) {
      CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
    }
    iVar3 = 0;
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x68);
    ShowWindow(pHVar1,iVar3);
    iVar3 = 5;
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x18);
    ShowWindow(pHVar1,iVar3);
  }
  else if (param_1 == '\x01') {
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x18);
    BVar2 = IsWindowVisible(pHVar1);
    if (BVar2 != 0) {
      CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
    }
    iVar3 = 0;
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x18);
    ShowWindow(pHVar1,iVar3);
    iVar3 = 5;
    pHVar1 = (HWND)FUN_00472c90((int)this + 0x68);
    ShowWindow(pHVar1,iVar3);
  }
  return;
}

