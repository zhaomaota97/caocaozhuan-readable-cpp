/* Ghidra pseudocode, not original source. Address: 00410910 */

undefined4 * __fastcall FUN_00410910(undefined4 *param_1)

{
  *param_1 = 0xffffffff;
  param_1[1] = 0xffffffff;
  param_1[2] = 0;
  *(undefined2 *)(param_1 + 3) = 0xffff;
  param_1[4] = 0xffffffff;
  return param_1;
}

