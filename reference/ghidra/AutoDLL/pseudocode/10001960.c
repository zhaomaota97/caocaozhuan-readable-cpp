/* Ghidra pseudocode, not original source. Address: 10001960 */


void FUN_10001960(void)

{
  LOCK();
  if (DAT_1001e000 == 0) {
    DAT_1001e000 = 0;
  }
  UNLOCK();
                    /* WARNING: Could not recover jumptable at 0x10001995. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1001e9a8)();
  return;
}

