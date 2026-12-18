/* Ghidra pseudocode, not original source. Address: 0042e42b */

void __cdecl FUN_0042e42b(char *param_1,uint param_2,uint param_3,int param_4)

{
  uint local_14;
  uint local_c;
  
  for (local_c = 0; local_c < param_3; local_c = local_c + 1) {
    for (local_14 = 0; local_14 < param_2; local_14 = local_14 + 1) {
      if (*param_1 == (byte)((-(param_4 != 0) & 0xf3U) + 0x1f)) {
        *param_1 = '\x12';
      }
      else {
        *param_1 = (-(param_4 != 0) & 0xeeU) + 0x3a;
      }
      param_1 = param_1 + 1;
    }
  }
  return;
}

