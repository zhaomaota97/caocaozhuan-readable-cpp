/* Ghidra pseudocode, not original source. Address: 0047f304 */

void __cdecl FUN_0047f304(UINT param_1)

{
  if (DAT_004bc030 == 0) {
    DAT_004bc014 = 0;
    DAT_004bc030 = 1;
    DAT_004b93b4 = param_1;
    DestroyWindow(DAT_004bbe80);
                    /* WARNING: Subroutine does not return */
    ExitProcess(param_1);
  }
  return;
}

