/* Ghidra pseudocode, not original source. Address: 00425fa8 */

void FUN_00425fa8(void)

{
  int local_8;
  
  for (local_8 = 0; local_8 < 0x18; local_8 = local_8 + 1) {
    DestroyCursor((HCURSOR)(&DAT_00497ff0)[local_8]);
  }
  return;
}

