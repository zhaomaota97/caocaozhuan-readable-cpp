/* Ghidra pseudocode, not original source. Address: 00463fda */

void __thiscall FUN_00463fda(void *this,undefined4 param_1)

{
  undefined4 local_1c [2];
  undefined4 local_14;
  
  local_1c[0] = 1;
  local_14 = param_1;
  SendMessageA(*(HWND *)((int)this + 0x10),0x100d,0xffffffff,(LPARAM)local_1c);
  return;
}

