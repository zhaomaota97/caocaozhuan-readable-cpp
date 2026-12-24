/* Ghidra pseudocode, not original source. Address: 10002f91 */


/* Library Function - Single Match
    int __stdcall dllmain_crt_dispatch(struct HINSTANCE__ * const,unsigned long,void * const)
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

int dllmain_crt_dispatch(HINSTANCE__ *param_1,ulong param_2,void *param_3)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  undefined3 extraout_var;
  
  if (param_2 == 0) {
    bVar2 = FUN_100030ee(param_3 != (void *)0x0);
    uVar3 = CONCAT31(extraout_var,bVar2);
  }
  else if (param_2 == 1) {
    uVar3 = FUN_10002fe4(param_1,param_3);
  }
  else {
    if (param_2 == 2) {
      bVar1 = ___scrt_dllmain_crt_thread_attach();
    }
    else {
      if (param_2 != 3) {
        return 1;
      }
      bVar1 = ___scrt_dllmain_crt_thread_detach();
    }
    uVar3 = (uint)bVar1;
  }
  return uVar3;
}

