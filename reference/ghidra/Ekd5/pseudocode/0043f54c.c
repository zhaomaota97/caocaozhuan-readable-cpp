/* Ghidra pseudocode, not original source. Address: 0043f54c */

uint __cdecl FUN_0043f54c(uint param_1,byte param_2)

{
  if (param_2 < 4) {
    if (param_2 < 3) {
      param_1 = (param_1 * 7) / 10;
    }
  }
  else {
    param_1 = (param_1 * 0xc) / 10;
  }
  return param_1;
}

