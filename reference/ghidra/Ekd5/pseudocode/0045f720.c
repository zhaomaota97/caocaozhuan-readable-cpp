/* Ghidra pseudocode, not original source. Address: 0045f720 */

void __fastcall FUN_0045f720(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485761;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &PTR_FUN_004867c8;
  local_8 = 0;
  FUN_0040e460((int)param_1);
  local_8 = 0xffffffff;
  FUN_0042b510();
  ExceptionList = local_10;
  return;
}

