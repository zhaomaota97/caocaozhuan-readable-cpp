/* Ghidra pseudocode, not original source. Address: 0047f6b7 */

void __cdecl
FUN_0047f6b7(int param_1,int param_2,int param_3,int param_4,byte *param_5,byte *param_6)

{
  int iVar1;
  int iVar2;
  
  iVar1 = param_3 - param_1;
  if (0 < param_2) {
    param_3 = param_2;
    do {
      iVar2 = param_1;
      if (0 < param_1) {
        do {
          *param_6 = *param_6 | *param_5;
          param_5 = param_5 + 1;
          param_6 = param_6 + 1;
          iVar2 = iVar2 + -1;
        } while (iVar2 != 0);
      }
      param_6 = param_6 + iVar1;
      param_5 = param_5 + (param_4 - param_1);
      param_3 = param_3 + -1;
    } while (param_3 != 0);
  }
  return;
}

