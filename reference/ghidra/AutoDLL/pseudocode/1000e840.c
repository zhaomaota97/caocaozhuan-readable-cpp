/* Ghidra pseudocode, not original source. Address: 1000e840 */


/* Library Function - Single Match
    __set_new_mode
   
   Libraries: Visual Studio 2015 Release, Visual Studio 2017 Release, Visual Studio 2019 Release */

undefined4 __cdecl __set_new_mode(int param_1)

{
  undefined4 uVar1;
  __acrt_ptd *p_Var2;
  
  uVar1 = DAT_1001f87c;
  if ((param_1 != 0) && (param_1 != 1)) {
    p_Var2 = FUN_1000a95b();
    *(undefined4 *)p_Var2 = 0x16;
    FUN_1000a7dd();
    return 0xffffffff;
  }
  LOCK();
  DAT_1001f87c = param_1;
  UNLOCK();
  return uVar1;
}

