/* Ghidra pseudocode, not original source. Address: 0040bef7 */

void __cdecl FUN_0040bef7(HWND param_1,uint param_2,undefined1 param_3,undefined1 param_4)

{
  undefined4 local_50 [16];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485019;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040dec0(local_50);
  local_8 = 0;
  FUN_004700c4(local_50,param_1,param_2,param_3,param_4);
  local_8 = 0xffffffff;
  FUN_0040df20((int)local_50);
  ExceptionList = local_10;
  return;
}

