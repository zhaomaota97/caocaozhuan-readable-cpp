/* Ghidra pseudocode, not original source. Address: 1000d80b */


int __thiscall FUN_1000d80b(void *this,undefined4 param_1)

{
  FARPROC pFVar1;
  int iVar2;
  
  if (DAT_10020068 == (FARPROC)0xffffffff) {
LAB_1000d850:
    iVar2 = -0x3ffffddb;
  }
  else {
    pFVar1 = DAT_10020068;
    if (DAT_10020068 == (FARPROC)0x0) {
      pFVar1 = FUN_1000d6db(this,0x1a,"AppPolicyGetProcessTerminationMethod",(int *)&DAT_10018890,
                            (int *)"AppPolicyGetProcessTerminationMethod");
      if (pFVar1 == (FARPROC)0x0) goto LAB_1000d850;
    }
    (*(code *)PTR_guard_check_icall_100161d4)(0xfffffffa,param_1);
    iVar2 = (*pFVar1)();
  }
  return iVar2;
}

