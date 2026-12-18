/* Ghidra pseudocode, not original source. Address: 00472de0 */

void __fastcall FUN_00472de0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_00485b64;
  local_10 = ExceptionList;
  local_8 = 2;
  ExceptionList = &local_10;
  FUN_0040e1f0(param_1 + 0x3a3);
  local_8._0_1_ = 1;
  FUN_00475790(param_1 + 0x36d);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00475790(param_1 + 0x17);
  local_8 = 0xffffffff;
  FUN_00475830(param_1);
  ExceptionList = local_10;
  return;
}

