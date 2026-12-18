/* Ghidra pseudocode, not original source. Address: 0046a917 */

undefined4 * __fastcall FUN_0046a917(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004858d0;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00473010(param_1 + 3);
  local_8 = 0;
  FUN_00473060(param_1 + 0x38);
  local_8._0_1_ = 1;
  FUN_00472f50(param_1 + 0x6c);
  local_8._0_1_ = 2;
  FUN_0040e290(param_1 + 0x9f);
  local_8 = CONCAT31(local_8._1_3_,3);
  *param_1 = 0;
  *(undefined1 *)(param_1 + 2) = 0;
  FUN_00472a30(param_1 + 3,param_1 + 0x6c);
  FUN_00472fd0(param_1 + 0x6c,param_1 + 3);
  ExceptionList = local_10;
  return param_1;
}

