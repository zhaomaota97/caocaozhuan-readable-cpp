/* Ghidra pseudocode, not original source. Address: 1000dabf */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

uint FUN_1000dabf(int *param_1)

{
  byte bVar1;
  uint uVar2;
  undefined4 local_14;
  
  ___acrt_lock(*param_1);
  bVar1 = (byte)DAT_1001e040 & 0x1f;
  uVar2 = DAT_1001f868 ^ DAT_1001e040;
  FUN_1000db1b();
  ExceptionList = local_14;
  return uVar2 >> bVar1 | uVar2 << 0x20 - bVar1;
}

