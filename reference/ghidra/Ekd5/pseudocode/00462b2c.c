/* Ghidra pseudocode, not original source. Address: 00462b2c */

void __thiscall FUN_00462b2c(void *this,int param_1)

{
  LRESULT LVar1;
  int iVar2;
  int iVar3;
  UINT uFlags;
  
  if (param_1 == 0) {
    ShowWindow(*(HWND *)((int)this + 0xc),0);
    if ((0 < *(int *)((int)this + 0x14)) &&
       (LVar1 = SendMessageA(*(HWND *)((int)this + 8),0x173,0,0), LVar1 != 0)) {
      SendMessageA(*(HWND *)((int)this + 8),0x172,0,0);
      uFlags = 0x26;
      iVar2 = FUN_00409c11((int *)((int)this + 0x18));
      iVar2 = iVar2 + 2;
      iVar3 = FUN_00409bf2((int *)((int)this + 0x18));
      SetWindowPos(*(HWND *)((int)this + 8),(HWND)0x0,0,0,iVar3 + 2,iVar2,uFlags);
    }
  }
  else if (*(int *)((int)this + 0x14) == 0) {
    ShowWindow(*(HWND *)((int)this + 0xc),5);
  }
  else {
    FUN_00462bde((int)this);
  }
  return;
}

