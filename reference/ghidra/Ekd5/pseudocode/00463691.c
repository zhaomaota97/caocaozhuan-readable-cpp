/* Ghidra pseudocode, not original source. Address: 00463691 */

undefined4 __thiscall FUN_00463691(void *this,int param_1,undefined4 param_2,uint param_3)

{
  HWND hWnd;
  LRESULT LVar1;
  undefined4 uVar2;
  tagRECT *lpRect;
  int local_28;
  tagRECT local_18;
  uint local_8;
  
  if (param_1 == 5) {
    if (0 < *(int *)((int)this + 0xc)) {
      lpRect = &local_18;
      hWnd = GetParent(*(HWND *)((int)this + 8));
      GetClientRect(hWnd,lpRect);
      local_8 = local_18.right - local_18.left;
      if (((param_3 & 0xffff) != local_8) || (param_3 >> 0x10 != *(int *)((int)this + 0xc) - 2U)) {
        SetWindowPos(*(HWND *)((int)this + 8),(HWND)0x0,0,0,local_8,*(int *)((int)this + 0xc),6);
      }
      return 0;
    }
  }
  else {
    if (param_1 == 0x201) {
      uVar2 = (**(code **)(*(int *)this + 4))(0x201,param_2,param_3);
      local_28 = 0;
      while( true ) {
        if (*(int *)((int)this + 0x14) <= local_28) {
          return uVar2;
        }
        if ((*(int *)(*(int *)((int)this + 0x10) + 4 + local_28 * 0x14) != 0) &&
           (LVar1 = SendMessageA(*(HWND *)((int)this + 8),0x40b,
                                 *(WPARAM *)(*(int *)((int)this + 0x10) + 4 + local_28 * 0x14),0),
           LVar1 != 0)) break;
        local_28 = local_28 + 1;
      }
      CRichEditView::OnUpdateCharBold((CRichEditView *)&DAT_004b69b0,(CCmdUI *)0x0);
      return uVar2;
    }
    if (param_1 == 0x311) {
      FUN_0047257e(*(HWND *)((int)this + 8));
    }
  }
  uVar2 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return uVar2;
}

