/* Ghidra pseudocode, not original source. Address: 0046af6e */

void __thiscall FUN_0046af6e(void *this,char param_1)

{
  BOOL BVar1;
  HWND pHVar2;
  int iVar3;
  
  if ((*(char *)((int)this + 8) != param_1) && (BVar1 = IsWindowVisible(*(HWND *)this), BVar1 != 0))
  {
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
  }
  if (param_1 == '\0') {
    FUN_004698dd((void *)((int)this + 0x1b0),1);
    iVar3 = 0;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xe0);
    ShowWindow(pHVar2,iVar3);
    iVar3 = 5;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xc);
    ShowWindow(pHVar2,iVar3);
  }
  else if (param_1 == '\x01') {
    FUN_004698dd((void *)((int)this + 0x1b0),0);
    iVar3 = 0;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xc);
    ShowWindow(pHVar2,iVar3);
    iVar3 = 5;
    pHVar2 = (HWND)FUN_00472c90((int)this + 0xe0);
    ShowWindow(pHVar2,iVar3);
  }
  *(char *)((int)this + 8) = param_1;
  return;
}

