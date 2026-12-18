/* Ghidra pseudocode, not original source. Address: 0040dec0 */

undefined4 * __fastcall FUN_0040dec0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485049;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040df70(param_1);
  local_8 = 0;
  FUN_00463322(param_1 + 0xb);
  *param_1 = &PTR_FUN_00486458;
  ExceptionList = local_10;
  return param_1;
}

