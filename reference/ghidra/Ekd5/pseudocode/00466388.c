/* Ghidra pseudocode, not original source. Address: 00466388 */

void __thiscall FUN_00466388(void *this,int param_1)

{
  int iVar1;
  HWND hWnd;
  RECT *lprcUpdate;
  HRGN hrgnUpdate;
  UINT flags;
  undefined4 local_8;
  
  local_8 = 0;
  if (-1 < param_1) {
    iVar1 = (**(code **)(*(int *)this + 0x20))(param_1);
    if (iVar1 != 0) {
      local_8 = FUN_00466446(this,param_1);
    }
  }
  iVar1 = FUN_00472840(*(int *)((int)this + 0x50));
  *(uint *)((int)this + 0x54) = iVar1 - local_8;
  flags = 1;
  hrgnUpdate = (HRGN)0x0;
  lprcUpdate = (RECT *)0x0;
  hWnd = GetDlgItem(*(HWND *)((int)this + 0xc),0x564);
  RedrawWindow(hWnd,lprcUpdate,hrgnUpdate,flags);
  return;
}

