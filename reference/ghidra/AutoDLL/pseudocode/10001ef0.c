/* Ghidra pseudocode, not original source. Address: 10001ef0 */


void ASave(void)

{
                    /* 0x1ef0  1  ASave */
  if (DAT_1001e99c == (code *)0x0) {
    FUN_10001b50();
  }
                    /* WARNING: Could not recover jumptable at 0x10001f02. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (*DAT_1001e99c)();
  return;
}

