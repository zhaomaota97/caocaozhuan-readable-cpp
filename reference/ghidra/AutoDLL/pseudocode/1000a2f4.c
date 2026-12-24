/* Ghidra pseudocode, not original source. Address: 1000a2f4 */


/* WARNING: Function: __EH_prolog3 replaced with injection: EH_prolog3 */
/* WARNING: Function: __EH_epilog3 replaced with injection: EH_epilog3 */

void FUN_1000a2f4(void)

{
  int iVar1;
  __acrt_ptd *p_Var2;
  
  if ((DAT_1001e0d0 == 0xffffffff) || (iVar1 = FUN_1000d89e(DAT_1001e0d0), iVar1 == 0)) {
    p_Var2 = FUN_1000a1af();
    if (p_Var2 != (__acrt_ptd *)0x0) {
      return;
    }
  }
  else if (iVar1 != -1) {
    return;
  }
                    /* WARNING: Subroutine does not return */
  _abort();
}

