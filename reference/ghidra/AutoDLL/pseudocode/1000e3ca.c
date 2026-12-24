/* Ghidra pseudocode, not original source. Address: 1000e3ca */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

int FUN_1000e3ca(void)

{
  int iVar1;
  int iVar2;
  undefined **ppuVar3;
  undefined4 uStack_14;
  
  iVar2 = FUN_1000a2e6();
  if (((*(uint *)(iVar2 + 0x350) & DAT_1001e778) != 0) &&
     (iVar1 = *(int *)(iVar2 + 0x4c), iVar1 != 0)) {
    ExceptionList = uStack_14;
    return iVar1;
  }
  ___acrt_lock(4);
  ppuVar3 = __updatetlocinfoEx_nolock((int *)(iVar2 + 0x4c),DAT_1001f430);
  FUN_1000e42a();
  if (ppuVar3 != (undefined **)0x0) {
    iVar2 = FUN_1000e433();
    return iVar2;
  }
                    /* WARNING: Subroutine does not return */
  _abort();
}

