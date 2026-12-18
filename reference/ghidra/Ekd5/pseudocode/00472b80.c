/* Ghidra pseudocode, not original source. Address: 00472b80 */

void __fastcall FUN_00472b80(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485af9;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_00475790((undefined4 *)(param_1 + 0x24));
  local_8 = 0xffffffff;
  FUN_0040e460(param_1);
  ExceptionList = local_10;
  return;
}

