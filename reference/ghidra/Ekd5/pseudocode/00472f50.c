/* Ghidra pseudocode, not original source. Address: 00472f50 */

undefined4 * __fastcall FUN_00472f50(undefined4 *param_1)

{
  FUN_00403380(param_1 + 0xc,0x20,3,FUN_00472ff0);
  FUN_00481440(param_1 + 0x24,0x14,3,FUN_00463322);
  *param_1 = &PTR_FUN_00487278;
  param_1[1] = 0;
  param_1[8] = 0;
  param_1[9] = 0;
  *(undefined1 *)(param_1 + 10) = 3;
  param_1[0xb] = 0;
  return param_1;
}

