/* Ghidra pseudocode, not original source. Address: 0047f61d */

void __cdecl FUN_0047f61d(size_t param_1,int param_2,int param_3,byte param_4,void *param_5)

{
  if (0 < param_2) {
    do {
      _memset(param_5,(uint)param_4,param_1);
      param_5 = (void *)((int)param_5 + param_3);
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

