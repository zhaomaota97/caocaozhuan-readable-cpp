/* Ghidra pseudocode, not original source. Address: 100035a0 */


/* Library Function - Single Match
    ___scrt_dllmain_after_initialize_c
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 ___scrt_dllmain_after_initialize_c(void)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  int iVar3;
  uint uVar4;
  
  bVar1 = ___scrt_is_ucrt_dll_in_use();
  if (CONCAT31(extraout_var,bVar1) == 0) {
    iVar3 = FUN_10003e1c();
    uVar4 = FUN_1000975f(iVar3);
    if (uVar4 != 0) {
      return uVar4 & 0xffffff00;
    }
    uVar2 = thunk_FUN_1000976a();
  }
  else {
    uVar2 = FUN_10003b02();
  }
  return CONCAT31((int3)((uint)uVar2 >> 8),1);
}

