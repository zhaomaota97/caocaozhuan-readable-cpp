/* Ghidra pseudocode, not original source. Address: 1000a586 */


undefined4 FUN_1000a586(void)

{
  undefined4 uVar1;
  
  uVar1 = DAT_1001f42c;
  LOCK();
  DAT_1001f42c = 1;
  UNLOCK();
  return uVar1;
}

