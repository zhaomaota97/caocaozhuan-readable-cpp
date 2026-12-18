/* Ghidra pseudocode, not original source. Address: 0047b120 */

void __fastcall FUN_0047b120(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  puStack_c = &LAB_00485ca9;
  local_10 = ExceptionList;
  local_8 = 0;
  ExceptionList = &local_10;
  FUN_0040b890(param_1 + 6);
  local_8 = 0xffffffff;
  FUN_0046279f(param_1);
  ExceptionList = local_10;
  return;
}

