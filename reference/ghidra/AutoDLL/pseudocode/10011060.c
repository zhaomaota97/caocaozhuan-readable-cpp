/* Ghidra pseudocode, not original source. Address: 10011060 */


/* Library Function - Single Match
    __msize_base
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

SIZE_T __cdecl __msize_base(LPCVOID param_1)

{
  __acrt_ptd *p_Var1;
  SIZE_T SVar2;
  
  if (param_1 == (LPCVOID)0x0) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x16;
    FUN_1000a7dd();
    return 0xffffffff;
  }
  SVar2 = HeapSize(DAT_1001f85c,0,param_1);
  return SVar2;
}

