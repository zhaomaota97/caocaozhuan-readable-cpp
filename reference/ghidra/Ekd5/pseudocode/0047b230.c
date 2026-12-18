/* Ghidra pseudocode, not original source. Address: 0047b230 */

undefined4 * __fastcall FUN_0047b230(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485d31;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0047b3c0(param_1);
  local_8 = 0;
  FUN_0047b2d0(param_1 + 6);
  local_8._0_1_ = 1;
  FUN_0047b2d0(param_1 + 0x13);
  local_8 = CONCAT31(local_8._1_3_,2);
  FUN_0047b2d0(param_1 + 0x20);
  *param_1 = &PTR_FUN_00487668;
  ExceptionList = local_10;
  return param_1;
}

