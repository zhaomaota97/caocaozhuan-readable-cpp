/* Ghidra pseudocode, not original source. Address: 00418b40 */

void __fastcall FUN_00418b40(undefined4 *param_1)

{
  int local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_0048510c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  *param_1 = &PTR_FUN_00486628;
  local_8 = 0;
  for (local_14 = 0; local_14 < (int)param_1[6]; local_14 = local_14 + 1) {
    FUN_00481020(*(undefined **)(param_1[7] + local_14 * 4));
  }
  FUN_00481020((undefined *)param_1[7]);
  FUN_00481020((undefined *)param_1[8]);
  local_8 = 0xffffffff;
  FUN_0042b510();
  ExceptionList = local_10;
  return;
}

