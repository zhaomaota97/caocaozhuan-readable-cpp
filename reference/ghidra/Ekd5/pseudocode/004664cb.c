/* Ghidra pseudocode, not original source. Address: 004664cb */

undefined1 __cdecl FUN_004664cb(undefined4 param_1)

{
  undefined1 uVar1;
  undefined4 local_a8 [38];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485864;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00472a50(local_a8);
  local_8 = 0;
  FUN_00472a10(local_a8,param_1);
  uVar1 = FUN_0046eafc(local_a8,DAT_004b6a68);
  local_8 = 0xffffffff;
  FUN_00472b80((int)local_a8);
  ExceptionList = local_10;
  return uVar1;
}

