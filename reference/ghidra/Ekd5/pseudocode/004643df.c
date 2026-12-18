/* Ghidra pseudocode, not original source. Address: 004643df */

int __thiscall FUN_004643df(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  int iVar3;
  int local_28;
  tagRECT local_24;
  tagRECT local_14;
  
  ShowScrollBar(*(HWND *)((int)this + 0x10),0,0);
  GetClientRect(*(HWND *)((int)this + 0x10),&local_24);
  local_28 = 0;
  LVar1 = FUN_00464239(this,&local_14);
  if (LVar1 != 0) {
    iVar2 = local_14.bottom - local_14.top;
    iVar3 = local_24.bottom - local_24.top;
    if (param_1 < 1) {
      local_28 = ((iVar3 - local_14.top) / iVar2) * iVar2 - (iVar3 - local_14.top);
    }
    else {
      local_28 = param_1 * iVar2 - (iVar3 - local_14.top);
    }
    GetWindowRect(*(HWND *)((int)this + 0x10),&local_24);
    SetWindowPos(*(HWND *)((int)this + 0x10),(HWND)0x0,0,0,local_24.right - local_24.left,
                 (local_24.bottom - local_24.top) + local_28,0xe);
  }
  return local_28;
}

