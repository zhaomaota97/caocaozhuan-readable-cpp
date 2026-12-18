/* Ghidra pseudocode, not original source. Address: 00461cb0 */

void FUN_00461cb0(void)

{
  undefined4 local_77c [475];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048579c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0046bfa5(local_77c);
  local_8 = 0;
  FUN_0046c030(local_77c,DAT_004b6a60,DAT_004b6a68);
  local_8 = 0xffffffff;
  FUN_00472600((int)local_77c);
  ExceptionList = local_10;
  return;
}

