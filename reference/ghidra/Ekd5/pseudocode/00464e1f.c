/* Ghidra pseudocode, not original source. Address: 00464e1f */

void __thiscall FUN_00464e1f(void *this,int param_1)

{
  uint uVar1;
  void *local_10;
  uint local_c;
  undefined4 local_8;
  
  uVar1 = (uint)(*(int *)((int)this + 0x1c) == param_1);
  local_8 = *(undefined4 *)(*(int *)((int)this + 0x18) + param_1 * 4);
  local_10 = this;
  local_c = uVar1;
  SendMessageA(*(HWND *)((int)this + 0x10),0x1030,(WPARAM)&local_10,0x46cfc3);
  if (uVar1 == 0) {
    *(int *)((int)this + 0x1c) = param_1;
  }
  else {
    *(undefined4 *)((int)this + 0x1c) = 0xffffffff;
  }
  return;
}

