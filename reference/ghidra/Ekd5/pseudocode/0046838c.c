/* Ghidra pseudocode, not original source. Address: 0046838c */

void __cdecl FUN_0046838c(HINSTANCE param_1,undefined4 param_2)

{
  undefined4 local_ea8 [934];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048587a;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00472cb0(local_ea8);
  local_8 = 0;
  FUN_004680b2(local_ea8,param_1,param_2);
  local_8 = 0xffffffff;
  FUN_00472de0(local_ea8);
  ExceptionList = local_10;
  return;
}

