/* Ghidra pseudocode, not original source. Address: 00464e90 */

undefined4 __thiscall FUN_00464e90(void *this,int param_1,uint param_2,short param_3)

{
  int iVar1;
  LRESULT LVar2;
  undefined1 local_30 [12];
  undefined4 local_24;
  undefined4 local_20;
  WPARAM local_8;
  
  if (((param_2 & 0xffff) == 0xffffffff) || (iVar1 = FUN_00463ecd((int)this), iVar1 == 0)) {
    return 0;
  }
  if (param_1 != *(int *)((int)this + 0x10)) {
    (**(code **)(*(int *)this + 0x40))();
    if (param_3 == 0x205) {
      (**(code **)(*(int *)this + 0x38))(0xffffffff);
    }
    return 0;
  }
  local_8 = (**(code **)(*(int *)this + 0x10))();
  if (-1 < (int)local_8) {
    LVar2 = SendMessageA(*(HWND *)((int)this + 0x10),0x102c,local_8,2);
    if (LVar2 != 2) {
      local_20 = 3;
      local_24 = 3;
      SendMessageA(*(HWND *)((int)this + 0x10),0x102b,local_8,(LPARAM)local_30);
    }
    SetCapture(*(HWND *)((int)this + 0x10));
    return 1;
  }
  (**(code **)(*(int *)this + 0x40))();
  if (param_3 == 0x205) {
    (**(code **)(*(int *)this + 0x38))(0xffffffff);
  }
  return 0;
}

