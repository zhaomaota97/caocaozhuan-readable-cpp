/* Ghidra pseudocode, not original source. Address: 0047c3cc */

void __fastcall FUN_0047c3cc(undefined4 *param_1)

{
  if (param_1[3] != 0) {
    param_1[2] = 0;
    param_1[3] = 0;
    *param_1 = 0;
                    /* WARNING: Subroutine does not return */
    ExitThread(0);
  }
  if (param_1[4] != 0) {
    param_1[5] = 1;
    while (param_1[4] != 0) {
      FUN_0047eac4();
    }
    param_1[5] = 0;
  }
  return;
}

