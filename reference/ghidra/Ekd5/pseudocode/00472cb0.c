/* Ghidra pseudocode, not original source. Address: 00472cb0 */

undefined4 * __fastcall FUN_00472cb0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485b34;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e250(param_1);
  local_8 = 0;
  FUN_00472d40(param_1 + 0x17);
  local_8._0_1_ = 1;
  FUN_00472d80(param_1 + 0x36d);
  local_8 = CONCAT31(local_8._1_3_,2);
  FUN_0040e290(param_1 + 0x3a3);
  *param_1 = &PTR_FUN_004870e8;
  param_1[0x14] = 0;
  param_1[0x15] = 0;
  ExceptionList = local_10;
  return param_1;
}

