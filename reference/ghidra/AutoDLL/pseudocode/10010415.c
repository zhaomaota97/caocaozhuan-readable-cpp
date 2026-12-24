/* Ghidra pseudocode, not original source. Address: 10010415 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

int FUN_10010415(void)

{
  int iVar1;
  int iVar2;
  undefined4 local_20;
  undefined4 local_14;
  
  local_20 = 0;
  ___acrt_lock(8);
  for (iVar2 = 3; iVar2 != DAT_1001f448; iVar2 = iVar2 + 1) {
    iVar1 = *(int *)(DAT_1001f44c + iVar2 * 4);
    if (iVar1 != 0) {
      if ((*(uint *)(iVar1 + 0xc) >> 0xd & 1) != 0) {
        iVar1 = FUN_10012a7e(*(FILE **)(DAT_1001f44c + iVar2 * 4));
        if (iVar1 != -1) {
          local_20 = local_20 + 1;
        }
      }
      DeleteCriticalSection((LPCRITICAL_SECTION)(*(int *)(DAT_1001f44c + iVar2 * 4) + 0x20));
      FUN_1000a970(*(LPVOID *)(DAT_1001f44c + iVar2 * 4));
      *(undefined4 *)(DAT_1001f44c + iVar2 * 4) = 0;
    }
  }
  FUN_100104b7();
  ExceptionList = local_14;
  return local_20;
}

