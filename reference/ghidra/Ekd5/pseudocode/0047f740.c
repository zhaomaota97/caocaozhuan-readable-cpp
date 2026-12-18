/* Ghidra pseudocode, not original source. Address: 0047f740 */

void __cdecl
FUN_0047f740(int param_1,int param_2,int param_3,int param_4,byte *param_5,byte *param_6,int param_7
            )

{
  byte bVar1;
  int iVar2;
  int iVar3;
  byte bVar4;
  
  iVar2 = param_3 - param_1;
  iVar3 = param_4 - param_1;
  if (0 < param_2) {
    param_4 = param_2;
    do {
      if (0 < param_1) {
        param_3 = param_1;
        do {
          bVar1 = *param_5;
          bVar4 = bVar1;
          if (param_7 != 7) {
            bVar4 = bVar1 & 0xf;
          }
          if (bVar4 != 0) {
            *param_6 = bVar1;
          }
          param_6 = param_6 + 1;
          param_5 = param_5 + 1;
          param_3 = param_3 + -1;
        } while (param_3 != 0);
      }
      param_6 = param_6 + iVar2;
      param_5 = param_5 + iVar3;
      param_4 = param_4 + -1;
    } while (param_4 != 0);
  }
  return;
}

