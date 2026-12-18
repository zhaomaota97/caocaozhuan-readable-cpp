/* Ghidra pseudocode, not original source. Address: 00483bc0 */

undefined4 FUN_00483bc0(void)

{
  undefined **ppuVar1;
  
  DAT_004bd764 = HeapCreate(1,0x1000,0);
  if (DAT_004bd764 == (HANDLE)0x0) {
    return 0;
  }
  ppuVar1 = FUN_00483ea0();
  if (ppuVar1 == (undefined **)0x0) {
    HeapDestroy(DAT_004bd764);
    return 0;
  }
  return 1;
}

