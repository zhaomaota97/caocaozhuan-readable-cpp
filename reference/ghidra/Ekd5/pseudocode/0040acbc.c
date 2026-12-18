/* Ghidra pseudocode, not original source. Address: 0040acbc */

void __fastcall FUN_0040acbc(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00484fd9;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  if (DAT_00492e24 != (HDC)0x0) {
    ExceptionList = &local_10;
    DeleteDC(DAT_00492e24);
  }
  if (param_1[8] != 0) {
    DeleteObject((HGDIOBJ)param_1[8]);
  }
  local_8 = 0xffffffff;
  FUN_0040b890(param_1);
  ExceptionList = local_10;
  return;
}

