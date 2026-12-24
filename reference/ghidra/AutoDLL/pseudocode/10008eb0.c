/* Ghidra pseudocode, not original source. Address: 10008eb0 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

uint FUN_10008eb0(void)

{
  uint uVar1;
  undefined4 local_14;
  
  ___acrt_lock(0);
  uVar1 = FUN_10008f8d(DAT_1001f2e8);
  FUN_10008efe();
  ExceptionList = local_14;
  return uVar1;
}

