/* Ghidra pseudocode, not original source. Address: 00426a71 */

void __cdecl FUN_00426a71(undefined2 *param_1,uint param_2,undefined2 param_3)

{
  uint local_8;
  
  for (local_8 = 0; local_8 < param_2; local_8 = local_8 + 1) {
    *param_1 = param_3;
    param_1 = param_1 + 1;
  }
  return;
}

