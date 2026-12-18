/* Ghidra pseudocode, not original source. Address: 00463bad */

undefined4 * __fastcall FUN_00463bad(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485819;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00462765(param_1);
  local_8 = 0;
  FUN_00472820(param_1 + 0x10);
  *param_1 = &PTR_FUN_00486f20;
  param_1[3] = 0;
  param_1[4] = 0;
  *(undefined1 *)(param_1 + 5) = 0;
  param_1[6] = 0;
  param_1[7] = 0xffffffff;
  param_1[8] = 0;
  param_1[9] = 0;
  param_1[10] = 0x1000013;
  param_1[0xb] = 0x1000015;
  param_1[0xc] = 0x100001e;
  param_1[0xd] = 0;
  param_1[0xe] = 0x10000aa;
  param_1[0x13] = 0;
  ExceptionList = local_10;
  return param_1;
}

