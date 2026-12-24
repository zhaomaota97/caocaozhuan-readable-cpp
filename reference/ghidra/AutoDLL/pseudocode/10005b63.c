/* Ghidra pseudocode, not original source. Address: 10005b63 */


void FUN_10005b63(void)

{
  code *pcVar1;
  int iVar2;
  
  iVar2 = ___vcrt_getptd();
  pcVar1 = *(code **)(iVar2 + 4);
  if (pcVar1 != (code *)0x0) {
    (*(code *)PTR_guard_check_icall_100161d4)();
    (*pcVar1)();
  }
                    /* WARNING: Subroutine does not return */
  FUN_10009c65();
}

