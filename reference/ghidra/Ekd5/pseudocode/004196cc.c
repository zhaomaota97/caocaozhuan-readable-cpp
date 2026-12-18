/* Ghidra pseudocode, not original source. Address: 004196cc */

undefined4 __cdecl FUN_004196cc(uint param_1)

{
  undefined4 uVar1;
  int local_2c [7];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485169;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040b830(local_2c);
  local_8 = 0;
  FUN_0040971d(local_2c,DAT_004b6a60,param_1);
  FUN_0040a51c(local_2c);
  uVar1 = FUN_004096f2(local_2c);
  local_8 = 0xffffffff;
  FUN_0040b890(local_2c);
  ExceptionList = local_10;
  return uVar1;
}

