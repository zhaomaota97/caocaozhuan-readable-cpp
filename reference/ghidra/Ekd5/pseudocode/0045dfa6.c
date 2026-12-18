/* Ghidra pseudocode, not original source. Address: 0045dfa6 */

undefined4 __thiscall FUN_0045dfa6(void *this,POINT *param_1)

{
  byte bVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 uVar2;
  
  bVar1 = FUN_0045df3c(param_1);
  uVar2 = extraout_var;
  if (bVar1 < 2) {
    SetCapture(DAT_004b5fe8);
    *(byte *)((int)this + 0x104) = bVar1;
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
    FUN_0045e3f9((int)this);
    uVar2 = extraout_var_00;
  }
  return CONCAT31(uVar2,bVar1);
}

