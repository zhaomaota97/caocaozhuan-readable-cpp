/* Ghidra pseudocode, not original source. Address: 0047f905 */

void __cdecl FUN_0047f905(uint param_1,int param_2,byte *param_3,byte *param_4)

{
  uint uVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = (int)param_1 >> 1;
  uVar1 = param_1 & 1;
  if (0 < param_2) {
    param_1 = param_2;
    do {
      if ((iVar2 != 0) && (iVar3 = iVar2, 0 < iVar2)) {
        do {
          *param_4 = *param_3 >> 4 | 0x10;
          param_4[1] = *param_3 & 0xf | 0x10;
          param_4 = param_4 + 2;
          param_3 = param_3 + 1;
          iVar3 = iVar3 + -1;
        } while (iVar3 != 0);
      }
      if (uVar1 != 0) {
        *param_4 = *param_3 >> 4 | 0x10;
        param_4 = param_4 + 1;
        param_3 = param_3 + 1;
      }
      param_1 = param_1 - 1;
    } while (param_1 != 0);
  }
  return;
}

