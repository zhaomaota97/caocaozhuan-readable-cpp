/* Ghidra pseudocode, not original source. Address: 0047c39a */

void __fastcall FUN_0047c39a(int *param_1)

{
  if ((*param_1 != 0) && (param_1[2] == 0)) {
    ResumeThread((HANDLE)*param_1);
    param_1[2] = 1;
  }
  return;
}

