/* Ghidra pseudocode, not original source. Address: 0040b518 */

void __fastcall FUN_0040b518(int *param_1)

{
  if (*param_1 != 0) {
    DeleteObject((HGDIOBJ)*param_1);
    *param_1 = 0;
  }
  return;
}

