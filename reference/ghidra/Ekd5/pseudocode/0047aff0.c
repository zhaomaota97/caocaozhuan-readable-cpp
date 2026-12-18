/* Ghidra pseudocode, not original source. Address: 0047aff0 */

void __fastcall FUN_0047aff0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_00485c3f;
  local_10 = ExceptionList;
  local_8 = 4;
  ExceptionList = &local_10;
  FUN_0047b170(param_1 + 0x38);
  local_8._0_1_ = 3;
  FUN_0047b170(param_1 + 0x2d);
  local_8._0_1_ = 2;
  FUN_0047b120(param_1 + 0x20);
  local_8._0_1_ = 1;
  FUN_0047b120(param_1 + 0x13);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_0047b120(param_1 + 6);
  local_8 = 0xffffffff;
  FUN_0040e1f0(param_1);
  ExceptionList = local_10;
  return;
}

