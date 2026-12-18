/* Ghidra pseudocode, not original source. Address: 00469ecb */

void __thiscall FUN_00469ecb(void *this,short param_1,HWND param_2)

{
  WPARAM wParam;
  LRESULT LVar1;
  undefined1 *puVar2;
  int iVar3;
  byte *pbVar4;
  HWND pHVar5;
  bool bVar6;
  BOOL BVar7;
  int local_18;
  int local_10;
  LRESULT local_c;
  uint local_8;
  
  local_8 = 1;
  bVar6 = param_2 == (HWND)0x0;
  if (bVar6) {
    param_2 = GetDlgItem(*(HWND *)((int)this + 4),0x44a);
  }
  local_8 = (uint)!bVar6;
  if (param_1 == 7) {
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
  }
  else if (param_1 == 9) {
    wParam = SendMessageA(param_2,0x147,0,0);
    if (wParam == 0xffffffff) {
      FUN_004698dd(this,0);
    }
    else {
      local_c = SendMessageA(param_2,0x146,0,0);
      if ((int)wParam < 1) {
        BVar7 = 0;
        pHVar5 = GetDlgItem(*(HWND *)((int)this + 4),0x403);
        EnableWindow(pHVar5,BVar7);
      }
      else {
        BVar7 = 1;
        pHVar5 = GetDlgItem(*(HWND *)((int)this + 4),0x403);
        EnableWindow(pHVar5,BVar7);
      }
      if ((int)wParam < local_c + -1) {
        BVar7 = 1;
        pHVar5 = GetDlgItem(*(HWND *)((int)this + 4),0x404);
        EnableWindow(pHVar5,BVar7);
      }
      else {
        BVar7 = 0;
        pHVar5 = GetDlgItem(*(HWND *)((int)this + 4),0x404);
        EnableWindow(pHVar5,BVar7);
      }
      LVar1 = SendMessageA(param_2,0x148,wParam,(LPARAM)&local_10);
      if ((LVar1 != -1) && (local_10 != *(int *)((int)this + 0x20))) {
        if (local_8 != 0) {
          CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
        }
        *(int *)((int)this + 0x20) = local_10;
        FUN_004698af(this);
        puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004a1110,0,0,4);
        iVar3 = FUN_004075a7(*(ushort **)((int)this + 0x20));
        FUN_0041fc89(&DAT_004ac538,iVar3,puVar2);
        FUN_0047cae3(0x10);
        FUN_0047d1ca(7);
        FUN_0047d1f1(4,0x12,0);
        pbVar4 = (byte *)FUN_0040e090(&DAT_004a1110);
        FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_004868e8,DAT_004868ec,pbVar4);
        FUN_0047cae3(0);
        for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
          FUN_0046942a(this,(byte)local_18);
        }
        (**(code **)(**(int **)((int)this + 0x24) + 0x54))();
      }
    }
  }
  else if ((param_1 == 10) && (pHVar5 = GetFocus(), pHVar5 == param_2)) {
    CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x1);
  }
  return;
}

