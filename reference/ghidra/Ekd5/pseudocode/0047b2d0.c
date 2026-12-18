/* Ghidra pseudocode, not original source. Address: 0047b2d0 */

undefined4 * __fastcall FUN_0047b2d0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485d89;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00462765(param_1);
  local_8 = 0;
  FUN_0040b830(param_1 + 6);
  *param_1 = &PTR_FUN_004876d0;
  param_1[3] = 0;
  param_1[5] = 0;
  ExceptionList = local_10;
  return param_1;
}

