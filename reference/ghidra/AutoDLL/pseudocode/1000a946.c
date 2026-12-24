/* Ghidra pseudocode, not original source. Address: 1000a946 */


__acrt_ptd * FUN_1000a946(void)

{
  __acrt_ptd *p_Var1;
  __acrt_ptd *p_Var2;
  
  p_Var1 = FUN_1000a337();
  p_Var2 = (__acrt_ptd *)&DAT_1001e1a0;
  if (p_Var1 != (__acrt_ptd *)0x0) {
    p_Var2 = p_Var1 + 0x14;
  }
  return p_Var2;
}

