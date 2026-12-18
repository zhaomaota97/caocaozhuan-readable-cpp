/* Ghidra pseudocode, not original source. Address: 0040e120 */

void __fastcall FUN_0040e120(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004850ac;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_0040e1f0((undefined4 *)(param_1 + 0x6a8));
  local_8 = 0xffffffff;
  FUN_00475790((undefined4 *)(param_1 + 0x14));
  ExceptionList = local_10;
  return;
}

