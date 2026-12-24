/* Ghidra pseudocode, not original source. Address: 10002f39 */


void FUN_10002f39(uint param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_10015b87;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  local_8 = 0;
  operator_new(param_1);
  FUN_10002f7c();
  return;
}

