/* Ghidra pseudocode, not original source. Address: 10009c65 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

void FUN_10009c65(void)

{
  code *pcVar1;
  int iVar2;
  
  iVar2 = FUN_1000a2e6();
  pcVar1 = *(code **)(iVar2 + 0xc);
  if (pcVar1 != (code *)0x0) {
    (*(code *)PTR_guard_check_icall_100161d4)();
    (*pcVar1)();
  }
                    /* WARNING: Subroutine does not return */
  _abort();
}

