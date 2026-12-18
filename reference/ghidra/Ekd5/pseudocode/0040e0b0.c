/* Ghidra pseudocode, not original source. Address: 0040e0b0 */

undefined4 * __fastcall FUN_0040e0b0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_0048508c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_0040e3a0(param_1);
  FUN_0040e210(param_1 + 5);
  local_8 = 0;
  FUN_0040e290(param_1 + 0x1aa);
  *param_1 = &PTR_FUN_004864a8;
  ExceptionList = local_10;
  return param_1;
}

