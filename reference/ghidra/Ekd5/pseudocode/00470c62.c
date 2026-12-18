/* Ghidra pseudocode, not original source. Address: 00470c62 */

void __thiscall FUN_00470c62(void *this,int param_1)

{
  tagRECT local_38;
  RECT local_28;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  GetScrollRange(*(HWND *)((int)this + 4),1,&local_14,&local_10);
  if (param_1 < local_14) {
    param_1 = local_14;
  }
  else if ((local_10 - *(int *)((int)this + 0x10)) + 1 < param_1) {
    param_1 = (local_10 - *(int *)((int)this + 0x10)) + 1;
  }
  FUN_00470431((void *)((int)this + 0x1c),&local_c);
  if ((local_c != 0) && (local_8 != 0)) {
    local_18 = GetScrollPos(*(HWND *)((int)this + 4),1);
    local_28.left = 0;
    local_28.top = -local_8 * local_18;
    local_28.right = local_c * *(int *)((int)this + 0xc);
    local_28.bottom = local_8 * (((int)(0x32 / (longlong)*(int *)((int)this + 0xc)) - local_18) + 1)
    ;
    GetClientRect(*(HWND *)((int)this + 4),&local_38);
    ScrollWindowEx(*(HWND *)((int)this + 4),0,local_8 * (local_18 - param_1),&local_28,&local_38,
                   (HRGN)0x0,(LPRECT)0x0,3);
    if ((local_10 - *(int *)((int)this + 0x10)) + 1 == param_1) {
      if ((int)(0x32 % (longlong)*(int *)((int)this + 0xc)) != 0) {
        local_28.top = local_8 * (*(int *)((int)this + 0x10) + -1);
        local_28.left = local_c * (int)(0x32 % (longlong)*(int *)((int)this + 0xc));
        InvalidateRect(*(HWND *)((int)this + 4),&local_28,1);
      }
      local_38.top = local_8 * *(int *)((int)this + 0x10);
      InvalidateRect(*(HWND *)((int)this + 4),&local_38,1);
    }
    SetScrollPos(*(HWND *)((int)this + 4),1,param_1,1);
  }
  return;
}

