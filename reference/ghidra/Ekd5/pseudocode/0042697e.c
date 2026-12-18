/* Ghidra pseudocode, not original source. Address: 0042697e */

uint __cdecl FUN_0042697e(uint param_1,uint param_2)

{
  if (param_2 % param_1 != 0) {
    param_2 = (param_2 - param_2 % param_1) + param_1;
  }
  return param_2;
}

