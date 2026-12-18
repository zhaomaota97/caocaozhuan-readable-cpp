/* Ghidra pseudocode, not original source. Address: 0047af8a */

void __cdecl FUN_0047af8a(HINSTANCE param_1,HWND param_2)

{
  undefined4 local_6c [23];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485d72;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00479c45(local_6c);
  local_8 = 0;
  FUN_00479f5f(local_6c,param_1,param_2);
  local_8 = 0xffffffff;
  FUN_00475830(local_6c);
  ExceptionList = local_10;
  return;
}

