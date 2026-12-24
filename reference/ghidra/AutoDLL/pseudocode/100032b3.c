/* Ghidra pseudocode, not original source. Address: 100032b3 */


/* Library Function - Single Match
    int __stdcall dllmain_raw(struct HINSTANCE__ * const,unsigned long,void * const)
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

int dllmain_raw(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  code *pcVar1;
  int iVar2;
  
  pcVar1 = DAT_10016620;
  if (DAT_10016620 == (code *)0x0) {
    iVar2 = 1;
  }
  else {
    (*(code *)PTR_guard_check_icall_100161d4)(param_1,param_2,param_3);
    iVar2 = (*pcVar1)();
  }
  return iVar2;
}

