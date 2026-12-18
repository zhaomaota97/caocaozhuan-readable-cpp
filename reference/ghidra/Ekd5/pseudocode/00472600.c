/* Ghidra pseudocode, not original source. Address: 00472600 */

void __fastcall FUN_00472600(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_004859bc;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_00472680(param_1 + 0x6a0);
  local_8 = 0xffffffff;
  FUN_00472660((undefined4 *)(param_1 + 8));
  ExceptionList = local_10;
  return;
}

