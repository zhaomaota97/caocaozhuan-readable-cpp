/* Ghidra pseudocode, not original source. Address: 00403510 */

undefined4 * __fastcall FUN_00403510(undefined4 *param_1)

{
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00484f4c;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_00403320(param_1 + 2);
  local_8 = 0;
  FUN_00403420((undefined1 *)(param_1 + 7));
  FUN_00403600((undefined1 *)(param_1 + 0xc));
  *(undefined1 *)(param_1 + 0x16) = 0;
  param_1[0x15] = 0;
  param_1[0x14] = 0;
  param_1[0x13] = 0;
  param_1[0x12] = 0;
  param_1[0x11] = 0;
  param_1[0x17] = 0xfffffc18;
  param_1[0x18] = 0xfffffc18;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  param_1[6] = 0;
  ExceptionList = local_10;
  return param_1;
}

