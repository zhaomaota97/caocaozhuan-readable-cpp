/* Ghidra pseudocode, not original source. Address: 00472960 */

undefined4 * __fastcall FUN_00472960(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485a79;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040df70(param_1);
  local_8 = 0;
  FUN_00463322(param_1 + 0x80a);
  *param_1 = &PTR_FUN_00486fe8;
  ExceptionList = local_10;
  return param_1;
}

