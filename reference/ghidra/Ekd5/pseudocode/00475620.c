/* Ghidra pseudocode, not original source. Address: 00475620 */

undefined4 * __fastcall FUN_00475620(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485bb8;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e3a0(param_1);
  FUN_0040e290(param_1 + 3);
  local_8 = 0;
  FUN_00475750(param_1 + 6);
  local_8 = CONCAT31(local_8._1_3_,1);
  FUN_00475770(param_1 + 0x1a);
  *param_1 = &PTR_FUN_00487438;
  ExceptionList = local_10;
  return param_1;
}

