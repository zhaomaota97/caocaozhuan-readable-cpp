/* Ghidra pseudocode, not original source. Address: 1000a8ff */


/* Library Function - Single Match
    ___acrt_errno_map_os_error
   
   Library: Visual Studio 2019 Release */

void __cdecl ___acrt_errno_map_os_error(uint param_1)

{
  __acrt_ptd *p_Var1;
  uint uVar2;
  
  p_Var1 = FUN_1000a946();
  *(uint *)p_Var1 = param_1;
  uVar2 = FUN_1000a8a0(param_1);
  p_Var1 = FUN_1000a95b();
  *(uint *)p_Var1 = uVar2;
  return;
}

