/* Ghidra pseudocode, not original source. Address: 00482800 */

void FUN_00482800(void)

{
  void *local_14;
  undefined1 *puStack_10;
  undefined *puStack_c;
  undefined4 local_8;
  
  puStack_c = &DAT_00487818;
  puStack_10 = &LAB_00482c08;
  local_14 = ExceptionList;
  ExceptionList = &local_14;
  if (PTR_FUN_0048f344 != (undefined *)0x0) {
    local_8 = 1;
    ExceptionList = &local_14;
    (*(code *)PTR_FUN_0048f344)();
  }
  local_8 = 0xffffffff;
  FUN_0048286e();
  ExceptionList = local_14;
  return;
}

