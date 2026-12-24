/* Ghidra pseudocode, not original source. Address: 100030ee */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

bool __cdecl FUN_100030ee(char param_1)

{
  undefined4 uVar1;
  bool bVar2;
  void *local_14;
  
  if (DAT_1001ef14 < 1) {
    bVar2 = false;
  }
  else {
    DAT_1001ef14 = DAT_1001ef14 + -1;
    ___scrt_acquire_startup_lock();
    if (DAT_1001f248 != 2) {
                    /* WARNING: Subroutine does not return */
      FUN_1000380b();
    }
    FUN_10003639();
    __scrt_uninitialize_type_info();
    FUN_10003957();
    DAT_1001f248 = 0;
    FUN_1000318a();
    uVar1 = ___scrt_uninitialize_crt(param_1,'\0');
    bVar2 = (char)uVar1 != '\0';
    FUN_10003197();
  }
  ExceptionList = local_14;
  return bVar2;
}

