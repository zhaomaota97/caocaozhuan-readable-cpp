/* Ghidra pseudocode, not original source. Address: 0046bfa5 */

undefined4 * __fastcall FUN_0046bfa5(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485908;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004730b0(param_1 + 2);
  local_8 = 0;
  FUN_004730d0(param_1 + 0x1a8);
  local_8 = CONCAT31(local_8._1_3_,1);
  *param_1 = 0;
  FUN_00472a30(param_1 + 2,param_1 + 0x1a8);
  FUN_00472fd0(param_1 + 0x1a8,param_1 + 2);
  ExceptionList = local_10;
  return param_1;
}

