/* Ghidra pseudocode, not original source. Address: 1000a95b */


__acrt_ptd * FUN_1000a95b(void)

{
  __acrt_ptd *p_Var1;
  __acrt_ptd *p_Var2;
  
  p_Var1 = FUN_1000a337();
  p_Var2 = (__acrt_ptd *)&DAT_1001e19c;
  if (p_Var1 != (__acrt_ptd *)0x0) {
    p_Var2 = p_Var1 + 0x10;
  }
  return p_Var2;
}

