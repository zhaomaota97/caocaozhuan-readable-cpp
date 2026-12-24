/* Ghidra pseudocode, not original source. Address: 10003729 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

uint __cdecl FUN_10003729(int param_1)

{
  uint uVar1;
  void *local_14;
  
  uVar1 = 0x5a4d;
  if ((((IMAGE_DOS_HEADER_10000000.e_magic == (char  [2])0x5a4d) &&
       (uVar1 = IMAGE_DOS_HEADER_10000000.e_lfanew,
       *(int *)(IMAGE_DOS_HEADER_10000000.e_lfanew + 0x10000000) == 0x4550)) &&
      (*(short *)((int)IMAGE_DOS_HEADER_10000000.e_res_4_ + (IMAGE_DOS_HEADER_10000000.e_lfanew - 4)
                 ) == 0x10b)) &&
     ((uVar1 = FUN_1000352c(0x10000000,param_1 + 0xf0000000), uVar1 != 0 &&
      (-1 < *(int *)(uVar1 + 0x24))))) {
    ExceptionList = local_14;
    return CONCAT31((int3)(uVar1 >> 8),1);
  }
  ExceptionList = local_14;
  return uVar1 & 0xffffff00;
}

