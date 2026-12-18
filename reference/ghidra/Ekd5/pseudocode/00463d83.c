/* Ghidra pseudocode, not original source. Address: 00463d83 */

bool __thiscall FUN_00463d83(void *this,uint param_1,undefined4 param_2)

{
  LRESULT LVar1;
  undefined4 local_2c;
  uint local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  
  local_2c = 0xf;
  local_20 = 0;
  local_1c = 0;
  local_24 = 0;
  local_18 = 0xffffffff;
  local_14 = 0x20;
  local_28 = param_1 & 0xff;
  local_10 = 0xffffffff;
  local_c = param_2;
  LVar1 = SendMessageA(*(HWND *)((int)this + 0x10),0x1007,0,(LPARAM)&local_2c);
  return LVar1 != -1;
}

