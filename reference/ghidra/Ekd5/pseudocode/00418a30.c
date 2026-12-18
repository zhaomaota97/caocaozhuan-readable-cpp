/* Ghidra pseudocode, not original source. Address: 00418a30 */

undefined4 * __fastcall FUN_00418a30(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004850e9;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00418ae0(param_1);
  local_8 = 0;
  FUN_00403380(param_1 + 0x811,0x40,0x73,FUN_00418aa0);
  *param_1 = &PTR_FUN_00486610;
  ExceptionList = local_10;
  return param_1;
}

