/* Ghidra pseudocode, not original source. Address: 0047e621 */

void __cdecl
FUN_0047e621(uint param_1,int param_2,byte *param_3,undefined1 *param_4,undefined1 param_5,
            undefined1 param_6)

{
  int iVar1;
  undefined1 uVar2;
  uint uVar3;
  byte bVar4;
  int iVar5;
  
  iVar1 = (int)param_1 >> 3;
  if (0 < param_2) {
    do {
      for (; iVar1 != 0; iVar1 = iVar1 + -1) {
        bVar4 = *param_3;
        param_3 = param_3 + 1;
        iVar5 = 8;
        do {
          uVar2 = param_5;
          if ((bVar4 & 0x80) == 0) {
            uVar2 = param_6;
          }
          *param_4 = uVar2;
          param_4 = param_4 + 1;
          bVar4 = bVar4 << 1;
          iVar5 = iVar5 + -1;
        } while (iVar5 != 0);
      }
      if ((param_1 & 7) != 0) {
        bVar4 = *param_3;
        param_3 = param_3 + 1;
        for (uVar3 = param_1 & 7; uVar3 != 0; uVar3 = uVar3 - 1) {
          uVar2 = param_5;
          if ((bVar4 & 0x80) == 0) {
            uVar2 = param_6;
          }
          *param_4 = uVar2;
          param_4 = param_4 + 1;
          bVar4 = bVar4 << 1;
        }
      }
      param_2 = param_2 + -1;
      iVar1 = (int)param_1 >> 3;
    } while (param_2 != 0);
  }
  return;
}

