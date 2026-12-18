/* Ghidra pseudocode, not original source. Address: 0045f6b0 */

undefined4 * __fastcall FUN_0045f6b0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048572c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0045f710(param_1 + 9);
  local_8 = 0;
  FUN_0040e3e0(param_1);
  *param_1 = &PTR_FUN_004867c8;
  ExceptionList = local_10;
  return param_1;
}

