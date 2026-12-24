/* Ghidra pseudocode, not original source. Address: 10008f10 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

uint __cdecl FUN_10008f10(uint param_1)

{
  uint uVar1;
  undefined4 local_14;
  
  ___acrt_lock(0);
  uVar1 = FUN_10008f8d(DAT_1001f2e8);
  DAT_1001f2e8 = FUN_10008fa8(param_1);
  FUN_10008f6c();
  ExceptionList = local_14;
  return uVar1;
}

