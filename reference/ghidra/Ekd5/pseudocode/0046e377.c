/* Ghidra pseudocode, not original source. Address: 0046e377 */

void __fastcall FUN_0046e377(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485965;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &PTR_FUN_004865e0;
  local_8 = 0;
  FUN_0046e77e((int)param_1);
  local_8 = 0xffffffff;
  FUN_0046279f(param_1);
  ExceptionList = local_10;
  return;
}

