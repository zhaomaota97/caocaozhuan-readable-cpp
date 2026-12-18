/* Ghidra pseudocode, not original source. Address: 00472750 */

void __fastcall FUN_00472750(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  uint local_8;
  
  puStack_c = &LAB_00485a2b;
  local_10 = ExceptionList;
  local_8 = 1;
  ExceptionList = &local_10;
  FUN_0040e1f0((undefined4 *)(param_1 + 0x778));
  local_8 = local_8 & 0xffffff00;
  FUN_00475790((undefined4 *)(param_1 + 0x6a0));
  local_8 = 0xffffffff;
  FUN_00475790((undefined4 *)(param_1 + 0xc));
  ExceptionList = local_10;
  return;
}

