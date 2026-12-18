/* Ghidra pseudocode, not original source. Address: 004799b0 */

void __cdecl FUN_004799b0(uint param_1)

{
  if (param_1 < 0x200) {
    DAT_004b7504 = FUN_00479694(param_1);
    if (DAT_004b7504 == 0xffff) {
      FUN_00479954(param_1);
    }
    else {
      FUN_00479728(*(uint *)(&DAT_004b6cf0 + DAT_004b7504 * 4));
    }
  }
  return;
}

