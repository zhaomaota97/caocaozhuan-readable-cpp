/* Ghidra pseudocode, not original source. Address: 1000d91f */


/* Library Function - Single Match
    ___acrt_LocaleNameToLCID@8
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __thiscall ___acrt_LocaleNameToLCID_8(void *this,ushort *param_1,undefined4 param_2)

{
  FARPROC pFVar1;
  
  pFVar1 = FUN_1000d6b0(this);
  if (pFVar1 == (FARPROC)0x0) {
    ___acrt_DownlevelLocaleNameToLCID(param_1);
  }
  else {
    (*(code *)PTR_guard_check_icall_100161d4)(param_1,param_2);
    (*pFVar1)();
  }
  return;
}

