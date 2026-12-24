/* Ghidra pseudocode, not original source. Address: 10009334 */


void FUN_10009334(UINT param_1,char param_2)

{
  HANDLE hProcess;
  UINT uExitCode;
  
  if (param_2 != '\0') {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  FUN_100093a4(param_1);
                    /* WARNING: Subroutine does not return */
  ExitProcess(param_1);
}

