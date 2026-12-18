/* Ghidra pseudocode, not original source. Address: 0047c368 */

void __fastcall FUN_0047c368(int *param_1)

{
  if ((*param_1 != 0) && (param_1[2] != 0)) {
    SuspendThread((HANDLE)*param_1);
    param_1[2] = 0;
  }
  return;
}

