/* Ghidra pseudocode, not original source. Address: 10003b60 */


/* WARNING: Function: __SEH_prolog replaced with injection: SEH_prolog */
/* WARNING: Function: __SEH_epilog replaced with injection: EH_epilog3 */
/* Library Function - Single Match
    ___crtInitCritSecAndSpinCount
   
   Library: Visual Studio 2003 Release */

void __cdecl ___crtInitCritSecAndSpinCount(undefined4 param_1,undefined4 param_2)

{
  HMODULE hModule;
  
  if (DAT_10008bf0 == (code *)0x0) {
    if (DAT_10008920 != 1) {
      hModule = GetModuleHandleA("kernel32.dll");
      if (hModule != (HMODULE)0x0) {
        DAT_10008bf0 = GetProcAddress(hModule,"InitializeCriticalSectionAndSpinCount");
        if (DAT_10008bf0 != (FARPROC)0x0) goto LAB_10003bac;
      }
    }
    DAT_10008bf0 = ___crtInitCritSecNoSpinCount_8;
  }
LAB_10003bac:
  (*DAT_10008bf0)(param_1,param_2);
  return;
}

