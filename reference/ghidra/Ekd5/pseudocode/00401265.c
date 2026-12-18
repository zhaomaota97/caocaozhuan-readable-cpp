/* Ghidra pseudocode, not original source. Address: 00401265 */

undefined1 * __fastcall FUN_00401265(undefined1 *param_1)

{
  FUN_004033b0(param_1);
  *(undefined4 *)(param_1 + 0x298) = 0;
  *(undefined4 *)(param_1 + 0x29c) = 0;
  *(undefined4 *)(param_1 + 0x2a0) = 0;
  param_1[0x2a4] = 0;
  param_1[0x319] = 0;
  _memset(param_1 + 0x31c,0,0x3a0);
  _memset(param_1 + 0x6bc,0,0x3a0);
  _memset(param_1 + 0xa5c,0,0x1d0);
  _memset(param_1 + 0xc2c,0,0x1d0);
  _memset(param_1 + 0xdfc,0,0x1d4);
  *(undefined4 *)(param_1 + 0xfd0) = 0;
  return param_1;
}

