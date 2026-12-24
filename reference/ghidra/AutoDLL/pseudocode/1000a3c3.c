/* Ghidra pseudocode, not original source. Address: 1000a3c3 */


/* WARNING: Function: __EH_prolog3 replaced with injection: EH_prolog3 */
/* WARNING: Function: __EH_epilog3 replaced with injection: EH_epilog3 */

__acrt_ptd * __cdecl FUN_1000a3c3(undefined4 param_1,int param_2)

{
  __acrt_ptd *p_Var1;
  __acrt_ptd *p_Var2;
  bool bVar3;
  
  p_Var2 = (__acrt_ptd *)0x0;
  if (DAT_1001e0d0 != 0xffffffff) {
    p_Var1 = (__acrt_ptd *)FUN_1000d89e(DAT_1001e0d0);
    if (p_Var1 != (__acrt_ptd *)0x0) {
      bVar3 = p_Var1 == (__acrt_ptd *)0xffffffff;
      goto LAB_1000a3f4;
    }
  }
  p_Var1 = FUN_1000a1af();
  bVar3 = p_Var1 == (__acrt_ptd *)0x0;
LAB_1000a3f4:
  if (!bVar3) {
    p_Var2 = p_Var1 + param_2 * 0x364;
  }
  return p_Var2;
}

