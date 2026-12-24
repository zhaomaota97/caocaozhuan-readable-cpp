/* Ghidra pseudocode, not original source. Address: 10005a2d */


/* Library Function - Single Match
    ___vcrt_FlsAlloc
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl ___vcrt_FlsAlloc(undefined4 param_1)

{
  FARPROC pFVar1;
  
  pFVar1 = FUN_10005942(0,"FlsAlloc",(int *)&DAT_10017118,(int *)"FlsAlloc");
  if (pFVar1 != (FARPROC)0x0) {
    (*(code *)PTR_guard_check_icall_100161d4)(param_1);
    (*pFVar1)();
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x10005a62. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  TlsAlloc();
  return;
}

