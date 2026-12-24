/* Ghidra pseudocode, not original source. Address: 10002fe4 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

undefined4 __cdecl FUN_10002fe4(undefined4 param_1,undefined4 param_2)

{
  code *pcVar1;
  bool bVar2;
  bool bVar3;
  undefined4 uVar4;
  int iVar5;
  int *piVar6;
  void *local_14;
  
  uVar4 = ___scrt_initialize_crt(0);
  if ((char)uVar4 != '\0') {
    ___scrt_acquire_startup_lock();
    bVar2 = true;
    if (DAT_1001f248 != 0) {
                    /* WARNING: Subroutine does not return */
      FUN_1000380b();
    }
    DAT_1001f248 = 1;
    bVar3 = FUN_100035cb();
    if (bVar3) {
      FUN_1000392b();
      FUN_100034f1();
      FUN_1000350f();
      iVar5 = __initterm_e((undefined4 *)&DAT_100161e4,(undefined4 *)&DAT_100161f4);
      if ((iVar5 == 0) && (uVar4 = ___scrt_dllmain_after_initialize_c(), (char)uVar4 != '\0')) {
        FUN_10008dda((undefined4 *)&DAT_100161dc,(undefined4 *)&DAT_100161e0);
        DAT_1001f248 = 2;
        bVar2 = false;
      }
    }
    FUN_100030ca();
    if (!bVar2) {
      piVar6 = (int *)FUN_10003805();
      if ((*piVar6 != 0) && (uVar4 = FUN_10003729((int)piVar6), (char)uVar4 != '\0')) {
        pcVar1 = (code *)*piVar6;
        (*(code *)PTR_guard_check_icall_100161d4)(param_1,2,param_2);
        (*pcVar1)();
      }
      DAT_1001ef14 = DAT_1001ef14 + 1;
      ExceptionList = local_14;
      return 1;
    }
  }
  ExceptionList = local_14;
  return 0;
}

