/* Ghidra pseudocode, not original source. Address: 00403650 */

void __fastcall FUN_00403650(void *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00484f6c;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_004025ae(param_1,1);
  local_8 = 0xffffffff;
  FUN_00418f49((int *)((int)param_1 + 8));
  ExceptionList = local_10;
  return;
}

