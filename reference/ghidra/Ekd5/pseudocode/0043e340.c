/* Ghidra pseudocode, not original source. Address: 0043e340 */

undefined4 * __fastcall FUN_0043e340(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004853f9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e3e0(param_1);
  local_8 = 0;
  FUN_0043e410(param_1 + 9);
  *param_1 = &PTR_FUN_00486710;
  ExceptionList = local_10;
  return param_1;
}

