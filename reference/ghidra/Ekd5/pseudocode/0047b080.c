/* Ghidra pseudocode, not original source. Address: 0047b080 */

undefined4 * __fastcall FUN_0047b080(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485c8f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0047b3c0(param_1);
  local_8 = 0;
  FUN_0047b2d0(param_1 + 6);
  local_8._0_1_ = 1;
  FUN_0047b2d0(param_1 + 0x13);
  local_8._0_1_ = 2;
  FUN_0047b2d0(param_1 + 0x20);
  local_8._0_1_ = 3;
  FUN_0047b350(param_1 + 0x2d);
  local_8 = CONCAT31(local_8._1_3_,4);
  FUN_0047b350(param_1 + 0x38);
  *param_1 = &PTR_FUN_00487658;
  ExceptionList = local_10;
  return param_1;
}

