/* Ghidra pseudocode, not original source. Address: 10003605 */


/* Library Function - Single Match
    ___scrt_dllmain_exception_filter
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl
___scrt_dllmain_exception_filter
          (undefined4 param_1,int param_2,undefined4 param_3,undefined *param_4,int param_5,
          undefined4 param_6)

{
  bool bVar1;
  undefined3 extraout_var;
  
  bVar1 = ___scrt_is_ucrt_dll_in_use();
  if ((CONCAT31(extraout_var,bVar1) == 0) && (param_2 == 1)) {
    (*(code *)PTR_guard_check_icall_100161d4)(param_1,0,param_3);
    (*(code *)param_4)();
  }
  __seh_filter_dll(param_5,param_6);
  return;
}

