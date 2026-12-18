/* Ghidra pseudocode, not original source. Address: 004682d6 */

void __thiscall FUN_004682d6(void *this,char param_1)

{
  BOOL BVar1;
  HWND pHVar2;
  int iVar3;
  
  if ((*(char *)((int)this + 0x58) != param_1) &&
     (BVar1 = IsWindowVisible(*(HWND *)((int)this + 0x50)), BVar1 != 0)) {
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
  }
  if (param_1 == '\0') {
    iVar3 = 0;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xdb4);
    ShowWindow(pHVar2,iVar3);
    iVar3 = 5;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0x5c);
    ShowWindow(pHVar2,iVar3);
  }
  else if (param_1 == '\x01') {
    iVar3 = 0;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0x5c);
    ShowWindow(pHVar2,iVar3);
    iVar3 = 5;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xdb4);
    ShowWindow(pHVar2,iVar3);
  }
  *(char *)((int)this + 0x58) = param_1;
  return;
}

