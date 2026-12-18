/* Ghidra pseudocode, not original source. Address: 004033b0 */

undefined1 * __fastcall FUN_004033b0(undefined1 *param_1)

{
  FUN_00403420(param_1);
  _memset(param_1 + 0xb4,0,0xa0);
  _memset(param_1 + 0x154,0,0xa0);
  _memset(param_1 + 500,0,0xa0);
  *(undefined4 *)(param_1 + 0x294) = 0;
  return param_1;
}

