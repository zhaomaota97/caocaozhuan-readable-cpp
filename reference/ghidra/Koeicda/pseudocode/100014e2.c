/* Ghidra pseudocode, not original source. Address: 100014e2 */


/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* WARNING: Removing unreachable block (ram,0x10001596) */
/* Library Function - Single Match
    _doexit
   
   Library: Visual Studio 2003 Release */

void __cdecl doexit(UINT param_1,int param_2,int param_3)

{
  HANDLE hProcess;
  UINT uExitCode;
  
  __lock(8);
  if (DAT_10008960 == 1) {
    uExitCode = param_1;
    hProcess = GetCurrentProcess();
    TerminateProcess(hProcess,uExitCode);
  }
  DAT_1000895c = 1;
  DAT_10008958 = (undefined1)param_3;
  if (param_2 == 0) {
    if (DAT_10009128 != (undefined4 *)0x0) {
      while (DAT_10009124 = DAT_10009124 + -1, DAT_10009128 <= DAT_10009124) {
        if ((code *)*DAT_10009124 != (code *)0x0) {
          (*(code *)*DAT_10009124)();
        }
      }
    }
    __initterm((undefined4 *)&DAT_10008020);
  }
  __initterm((undefined4 *)&DAT_10008028);
  FUN_10001591();
  if (param_3 != 0) {
    return;
  }
  DAT_10008960 = 1;
  ___crtExitProcess(param_1);
  return;
}

