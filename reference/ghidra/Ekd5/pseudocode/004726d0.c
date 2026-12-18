/* Ghidra pseudocode, not original source. Address: 004726d0 */

void __fastcall FUN_004726d0(int param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  int local_8;
  
  puStack_c = &LAB_004859fa;
  local_10 = ExceptionList;
  local_8 = 2;
  ExceptionList = &local_10;
  FUN_0040e1f0((undefined4 *)(param_1 + 0x27c));
  local_8._0_1_ = 1;
  FUN_004726a0(param_1 + 0x1b0);
  local_8 = (uint)local_8._1_3_ << 8;
  FUN_00475790((undefined4 *)(param_1 + 0xe0));
  local_8 = 0xffffffff;
  FUN_00472660((undefined4 *)(param_1 + 0xc));
  ExceptionList = local_10;
  return;
}

