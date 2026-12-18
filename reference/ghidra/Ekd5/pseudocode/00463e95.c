/* Ghidra pseudocode, not original source. Address: 00463e95 */

void __fastcall FUN_00463e95(int *param_1)

{
  param_1[8] = param_1[8] + -1;
  if (param_1[8] < 1) {
    param_1[8] = 0;
    (**(code **)(*param_1 + 0x40))();
  }
  return;
}

