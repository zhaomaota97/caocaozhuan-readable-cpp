/* Ghidra pseudocode, not original source. Address: 0046befb */

void __thiscall FUN_0046befb(void *this,byte param_1)

{
  byte bVar1;
  ushort uVar2;
  uint uVar3;
  int iVar4;
  undefined2 extraout_var;
  
  if (param_1 < 3) {
    uVar3 = FUN_004065f0(*(void **)((int)this + 0x20),CONCAT31((int3)((uint)this >> 8),param_1));
    if ((uVar3 & 0xff) != 0xff) {
      bVar1 = FUN_0040d6e0(0x4b0770);
      if (199 < bVar1) {
        CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
      }
      iVar4 = FUN_00468cdc(this,param_1);
      if (iVar4 != 0) {
        CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x1);
        FUN_0046942a(this,param_1);
        FUN_004698af(this);
        uVar2 = FUN_00409500(*(ushort **)((int)this + 0x20));
        FUN_00479a01(CONCAT22(extraout_var,uVar2));
        FUN_004640cd(*(int **)((int)this + 0x24));
      }
    }
  }
  return;
}

