/* Ghidra pseudocode, not original source. Address: 00403600 */

undefined1 * __fastcall FUN_00403600(undefined1 *param_1)

{
  *param_1 = 0xff;
  param_1[1] = 0xff;
  param_1[2] = 0x10;
  param_1[3] = 0x10;
  *(undefined4 *)(param_1 + 4) = 0;
  *(undefined4 *)(param_1 + 8) = 0;
  *(undefined4 *)(param_1 + 0xc) = 0;
  param_1[0x10] = 0;
  return param_1;
}

