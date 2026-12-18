/* Ghidra pseudocode, not original source. Address: 00472a50 */

undefined4 * __fastcall FUN_00472a50(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485ab9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e3e0(param_1);
  local_8 = 0;
  FUN_00472ab0(param_1 + 9);
  *param_1 = &PTR_FUN_00487010;
  ExceptionList = local_10;
  return param_1;
}

