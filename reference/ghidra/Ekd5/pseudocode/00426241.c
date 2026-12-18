/* Ghidra pseudocode, not original source. Address: 00426241 */

void __thiscall FUN_00426241(void *this,HWND param_1,undefined4 *param_2)

{
  *(undefined4 *)((int)this + 0x18) = *param_2;
  *(undefined4 *)((int)this + 0x1c) = param_2[1];
  *(undefined4 *)((int)this + 0x10) = *(undefined4 *)((int)this + 0x18);
  *(undefined4 *)((int)this + 0x14) = *(undefined4 *)((int)this + 0x1c);
  ClientToScreen(param_1,(LPPOINT)((int)this + 0x10));
  SetCursorPos(*(int *)((int)this + 0x10),*(int *)((int)this + 0x14));
  return;
}

