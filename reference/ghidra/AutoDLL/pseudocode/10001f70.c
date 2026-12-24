/* Ghidra pseudocode, not original source. Address: 10001f70 */


void dummy(void)

{
                    /* 0x1f70  2  dummy */
  if (DAT_1001e9a0 == (code *)0x0) {
    FUN_10001b50();
  }
                    /* WARNING: Could not recover jumptable at 0x10001f82. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1001e9a0)();
  return;
}

