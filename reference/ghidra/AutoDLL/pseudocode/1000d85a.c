/* Ghidra pseudocode, not original source. Address: 1000d85a */


/* Library Function - Single Match
    ___acrt_AreFileApisANSI@0
   
   Library: Visual Studio 2019 Release */

int __fastcall ___acrt_AreFileApisANSI_0(void *param_1)

{
  FARPROC pFVar1;
  int iVar2;
  
  pFVar1 = FUN_1000d65b(param_1);
  if (pFVar1 != (FARPROC)0x0) {
    (*(code *)PTR_guard_check_icall_100161d4)();
    iVar2 = (*pFVar1)();
    return iVar2;
  }
  return 1;
}

