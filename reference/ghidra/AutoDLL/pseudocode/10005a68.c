/* Ghidra pseudocode, not original source. Address: 10005a68 */


/* Library Function - Single Match
    ___vcrt_FlsFree
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl ___vcrt_FlsFree(DWORD param_1)

{
  FARPROC pFVar1;
  
  pFVar1 = FUN_10005942(1,"FlsFree",(int *)&DAT_1001712c,(int *)"FlsFree");
  if (pFVar1 == (FARPROC)0x0) {
    TlsFree(param_1);
  }
  else {
    (*(code *)PTR_guard_check_icall_100161d4)();
    (*pFVar1)();
  }
  return;
}

