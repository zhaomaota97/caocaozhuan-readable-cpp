/* Ghidra pseudocode, not original source. Address: 00463322 */

undefined4 * __fastcall FUN_00463322(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485806;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00462765(param_1);
  local_8 = 0;
  FUN_0040b73e(param_1 + 3,0,0);
  *param_1 = &PTR_FUN_00486f10;
  ExceptionList = local_10;
  return param_1;
}

