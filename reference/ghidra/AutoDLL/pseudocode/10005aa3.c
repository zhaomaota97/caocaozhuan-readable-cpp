/* Ghidra pseudocode, not original source. Address: 10005aa3 */


/* Library Function - Single Match
    ___vcrt_FlsGetValue
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl ___vcrt_FlsGetValue(DWORD param_1)

{
  FARPROC pFVar1;
  
  pFVar1 = FUN_10005942(2,"FlsGetValue",(int *)&DAT_1001713c,(int *)"FlsGetValue");
  if (pFVar1 == (FARPROC)0x0) {
    TlsGetValue(param_1);
  }
  else {
    (*(code *)PTR_guard_check_icall_100161d4)();
    (*pFVar1)();
  }
  return;
}

