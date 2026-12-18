/* Ghidra pseudocode, not original source. Address: 00430a07 */

void __cdecl FUN_00430a07(char *param_1,char *param_2,uint param_3,uint param_4,char param_5)

{
  uint local_c;
  uint local_8;
  
  for (local_8 = 0; local_8 < param_4; local_8 = local_8 + 1) {
    for (local_c = 0; local_c < param_3; local_c = local_c + 1) {
      if (*param_2 != param_5) {
        *param_1 = param_5;
      }
      param_1 = param_1 + 1;
      param_2 = param_2 + 1;
    }
  }
  return;
}

