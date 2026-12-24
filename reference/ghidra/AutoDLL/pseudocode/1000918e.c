/* Ghidra pseudocode, not original source. Address: 1000918e */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

void __fastcall FUN_1000918e(undefined4 *param_1)

{
  code *pcVar1;
  void *local_14;
  
  if (DAT_1001f2f4 != '\0') {
    ExceptionList = local_14;
    return;
  }
  LOCK();
  DAT_1001f2ec = 1;
  UNLOCK();
  if (*(int *)*param_1 == 0) {
    if (DAT_1001f2f0 != DAT_1001e040) {
      pcVar1 = (code *)FUN_10008f8d(DAT_1001f2f0);
      (*(code *)PTR_guard_check_icall_100161d4)(0,0,0);
      (*pcVar1)();
    }
  }
  else if (*(int *)*param_1 != 1) goto LAB_100091ff;
  FUN_10009a99();
LAB_100091ff:
  if (*(int *)*param_1 == 0) {
    FUN_10008dda((undefined4 *)&DAT_100161f8,(undefined4 *)&DAT_10016208);
  }
  FUN_10008dda((undefined4 *)&DAT_1001620c,(undefined4 *)&DAT_10016210);
  if (*(int *)param_1[1] == 0) {
    DAT_1001f2f4 = '\x01';
    *(undefined1 *)param_1[2] = 1;
  }
  ExceptionList = local_14;
  return;
}

