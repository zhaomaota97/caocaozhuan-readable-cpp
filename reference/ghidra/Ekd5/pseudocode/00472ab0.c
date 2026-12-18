/* Ghidra pseudocode, not original source. Address: 00472ab0 */

undefined4 * __fastcall FUN_00472ab0(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485ad9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00472b40(param_1);
  local_8 = 0;
  FUN_004613f3(param_1 + 0x15,0,0,0,0x26);
  *param_1 = &PTR_FUN_00487038;
  param_1[0x14] = 0;
  param_1[0xb] = param_1[10];
  param_1[0xd] = param_1[0xc];
  ExceptionList = local_10;
  return param_1;
}

