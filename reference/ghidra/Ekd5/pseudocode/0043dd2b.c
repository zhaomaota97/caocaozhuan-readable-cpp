/* Ghidra pseudocode, not original source. Address: 0043dd2b */

undefined4 __cdecl FUN_0043dd2b(undefined4 param_1)

{
  undefined4 uVar1;
  undefined4 local_110 [64];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004853e2;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0043e340(local_110);
  local_8 = 0;
  FUN_00472a10(local_110,param_1);
  uVar1 = FUN_0046eba9(local_110,DAT_004b6a68);
  local_8 = 0xffffffff;
  FUN_0043e3a0((int)local_110);
  ExceptionList = local_10;
  return uVar1;
}

