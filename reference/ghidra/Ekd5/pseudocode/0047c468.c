/* Ghidra pseudocode, not original source. Address: 0047c468 */

void __fastcall FUN_0047c468(int *param_1)

{
  if (*param_1 != 0) {
    param_1[3] = 1;
    if (param_1[2] == 0) {
      FUN_0047c434(param_1);
    }
    while (*param_1 != 0) {
      FUN_0047eac4();
    }
  }
  return;
}

