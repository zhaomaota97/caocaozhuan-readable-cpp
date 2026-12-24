/* Ghidra pseudocode, not original source. Address: 1000497d */


undefined4 FUN_1000497d(void)

{
  DWORD DVar1;
  
  DVar1 = DAT_1001e0a0;
  if (DAT_1001e0a0 != 0xffffffff) {
    DVar1 = ___vcrt_FlsFree(DAT_1001e0a0);
    DAT_1001e0a0 = 0xffffffff;
  }
  return CONCAT31((int3)(DVar1 >> 8),1);
}

