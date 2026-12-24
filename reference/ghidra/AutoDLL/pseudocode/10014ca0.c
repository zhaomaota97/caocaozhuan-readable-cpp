/* Ghidra pseudocode, not original source. Address: 10014ca0 */


void __cdecl FUN_10014ca0(int param_1)

{
  __acrt_ptd *p_Var1;
  
  if (param_1 == 1) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x21;
  }
  else if ((param_1 == 2) || (param_1 == 3)) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x22;
    return;
  }
  return;
}

