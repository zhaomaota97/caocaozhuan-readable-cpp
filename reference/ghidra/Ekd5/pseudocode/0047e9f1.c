/* Ghidra pseudocode, not original source. Address: 0047e9f1 */

void __cdecl FUN_0047e9f1(int param_1,int param_2,byte *param_3)

{
  byte *pbVar1;
  int iVar2;
  
  if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
    param_1 = param_1 + 0x10;
  }
  if (param_1 < param_2 + param_1) {
    iVar2 = (param_2 + param_1) - param_1;
    pbVar1 = &DAT_004b954a + param_1 * 4;
    do {
      *param_3 = pbVar1[-2] >> (*(byte *)(&DAT_004ba228 + DAT_004bd044) & 0x1f);
      param_3[1] = *pbVar1 >> (*(byte *)(&DAT_004ba228 + DAT_004bd044) & 0x1f);
      param_3[2] = pbVar1[-1] >> (*(byte *)(&DAT_004ba228 + DAT_004bd044) & 0x1f);
      param_3 = param_3 + 3;
      iVar2 = iVar2 + -1;
      pbVar1 = pbVar1 + 4;
    } while (iVar2 != 0);
  }
  return;
}

