/* Ghidra pseudocode, not original source. Address: 0040df20 */

void __fastcall FUN_0040df20(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485069;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_0040e1f0((undefined4 *)(param_1 + 0x2c));
  local_8 = 0xffffffff;
  FUN_0040df90(param_1);
  ExceptionList = local_10;
  return;
}

