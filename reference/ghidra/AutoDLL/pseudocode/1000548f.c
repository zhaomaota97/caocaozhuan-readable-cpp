/* Ghidra pseudocode, not original source. Address: 1000548f */


/* WARNING: Function: __EH_prolog3_catch replaced with injection: EH_prolog3 */

void FUN_1000548f(undefined4 param_1)

{
  int iVar1;
  
  iVar1 = ___vcrt_getptd();
  if (*(int *)(iVar1 + 0x1c) == 0) {
    FUN_10005b63();
    iVar1 = ___vcrt_getptd();
    *(undefined4 *)(iVar1 + 0x1c) = param_1;
    FUN_100047f6((int *)0x0,(byte *)0x0);
  }
                    /* WARNING: Subroutine does not return */
  _abort();
}

