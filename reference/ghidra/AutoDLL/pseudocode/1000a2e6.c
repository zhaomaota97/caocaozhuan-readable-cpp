/* Ghidra pseudocode, not original source. Address: 1000a2e6 */


void FUN_1000a2e6(void)

{
  code *pcVar1;
  int iVar2;
  BOOL BVar3;
  __acrt_ptd *p_Var4;
  
  p_Var4 = FUN_1000a337();
  if (p_Var4 != (__acrt_ptd *)0x0) {
    return;
  }
  iVar2 = ___acrt_get_sigabrt_handler();
  if (iVar2 != 0) {
    FUN_1000dbd6(0x16);
  }
  if ((DAT_1001e0c0 & 2) != 0) {
    BVar3 = IsProcessorFeaturePresent(0x17);
    if (BVar3 != 0) {
      pcVar1 = (code *)swi(0x29);
      (*pcVar1)();
    }
    ___acrt_call_reportfault(3,0x40000015,1);
  }
                    /* WARNING: Subroutine does not return */
  __exit(3);
}

