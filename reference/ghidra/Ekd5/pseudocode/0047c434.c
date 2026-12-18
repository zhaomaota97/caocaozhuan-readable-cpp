/* Ghidra pseudocode, not original source. Address: 0047c434 */

void __fastcall FUN_0047c434(int *param_1)

{
  if (*param_1 != 0) {
    TerminateThread((HANDLE)*param_1,0);
    *param_1 = 0;
    param_1[2] = 0;
  }
  return;
}

