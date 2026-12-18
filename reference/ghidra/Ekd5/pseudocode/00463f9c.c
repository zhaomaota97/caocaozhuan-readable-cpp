/* Ghidra pseudocode, not original source. Address: 00463f9c */

undefined4 __thiscall FUN_00463f9c(void *this,undefined4 param_1)

{
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_c;
  
  local_2c = 4;
  local_28 = param_1;
  local_24 = 0;
  SendMessageA(*(HWND *)((int)this + 0x10),0x1005,0,(LPARAM)&local_2c);
  return local_c;
}

