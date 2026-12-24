/* Ghidra pseudocode, not original source. Address: 10008fdb */


/* Library Function - Single Match
    __seh_filter_dll
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 __cdecl __seh_filter_dll(int param_1,undefined4 param_2)

{
  undefined4 uVar1;
  
  if (param_1 != -0x1f928c9d) {
    return 0;
  }
  uVar1 = FUN_10008ffb(0xe06d7363,param_2);
  return uVar1;
}

