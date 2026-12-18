/* Ghidra pseudocode, not original source. Address: 00481440 */

void FUN_00481440(undefined4 param_1,undefined4 param_2,int param_3,undefined *param_4)

{
  int iVar1;
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_00487778;
  puStack_10 = &LAB_00482c08;
  local_14 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_14;
  for (iVar1 = 0; iVar1 < param_3; iVar1 = iVar1 + 1) {
    (*(code *)param_4)();
  }
  local_8 = 0xffffffff;
  FUN_004814b8();
  ExceptionList = local_14;
  return;
}

