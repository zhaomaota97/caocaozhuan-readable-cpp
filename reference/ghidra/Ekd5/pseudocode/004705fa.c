/* Ghidra pseudocode, not original source. Address: 004705fa */

void __thiscall FUN_004705fa(void *this,HDC param_1,HWND param_2)

{
  tagPOINT local_c;
  
  local_c.x = 0;
  local_c.y = 0;
  ClientToScreen(param_2,&local_c);
  ScreenToClient(*(HWND *)((int)this + 4),&local_c);
  local_c.x = local_c.x + *(int *)((int)this + 0x18);
  local_c.y = local_c.y + *(int *)((int)this + 0x1c);
  FUN_0047158b(param_1,param_2,1,&local_c.x);
  return;
}

