/* Ghidra pseudocode, not original source. Address: 0047ae51 */

void __thiscall FUN_0047ae51(void *this,int param_1)

{
  if (*(int *)((int)this + 0x58) != param_1) {
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
    *(int *)((int)this + 0x58) = param_1;
    SendMessageA(*(HWND *)((int)this + 0x10),0x1009,0,0);
    FUN_00479d12(this);
  }
  return;
}

