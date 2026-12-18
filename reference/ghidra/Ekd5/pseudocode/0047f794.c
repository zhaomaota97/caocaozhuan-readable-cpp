/* Ghidra pseudocode, not original source. Address: 0047f794 */

void __cdecl
FUN_0047f794(uint param_1,int param_2,int param_3,int param_4,undefined4 *param_5,
            undefined4 *param_6)

{
  if (0 < param_2) {
    do {
      FUN_004807f0(param_6,param_5,param_1);
      param_6 = (undefined4 *)((int)param_6 + param_4);
      param_5 = (undefined4 *)((int)param_5 + param_3);
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

