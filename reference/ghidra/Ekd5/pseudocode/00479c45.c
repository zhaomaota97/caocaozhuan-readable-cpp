/* Ghidra pseudocode, not original source. Address: 00479c45 */

undefined4 * __fastcall FUN_00479c45(undefined4 *param_1)

{
  undefined4 local_40;
  undefined4 local_3c;
  undefined4 local_38;
  undefined4 local_34;
  undefined4 local_30;
  undefined4 local_2c;
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined1 local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485d5f;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00463bad(param_1);
  local_8 = 0;
  *param_1 = &PTR_FUN_00487700;
  param_1[0x15] = 0;
  param_1[0x16] = 1;
  local_40 = 0;
  local_3c = 1;
  local_38 = 2;
  local_34 = 3;
  local_30 = 4;
  local_2c = 5;
  local_28 = 6;
  local_24 = 7;
  local_20 = 8;
  local_1c = 9;
  local_18 = 10;
  local_14 = 0xb;
  FUN_00463cfb(param_1,0xb,(int)&local_40);
  param_1[7] = 0;
  ExceptionList = local_10;
  return param_1;
}

