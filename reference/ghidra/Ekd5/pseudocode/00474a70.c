/* Ghidra pseudocode, not original source. Address: 00474a70 */

undefined4 * __fastcall FUN_00474a70(undefined4 *param_1)

{
  *param_1 = 1;
  param_1[1] = 0xffffffff;
  *(undefined1 *)(param_1 + 2) = 0x44;
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[8] = 0xffff;
  return param_1;
}

