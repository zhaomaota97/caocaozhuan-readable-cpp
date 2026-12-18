/* Ghidra pseudocode, not original source. Address: 0047f7c2 */

void __cdecl
FUN_0047f7c2(uint param_1,int param_2,int param_3,undefined1 param_4,undefined1 param_5,
            byte *param_6,undefined1 *param_7)

{
  undefined1 uVar1;
  uint uVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  int iVar6;
  undefined1 *puVar7;
  
  if (0 < param_2) {
    iVar5 = (int)param_1 >> 3;
    do {
      puVar7 = param_7;
      if ((iVar5 != 0) && (iVar6 = iVar5, 0 < iVar5)) {
        do {
          bVar3 = *param_6;
          param_6 = param_6 + 1;
          iVar4 = 8;
          do {
            uVar1 = param_4;
            if ((bVar3 & 0x80) == 0) {
              uVar1 = param_5;
            }
            *puVar7 = uVar1;
            puVar7 = puVar7 + 1;
            bVar3 = bVar3 << 1;
            iVar4 = iVar4 + -1;
          } while (iVar4 != 0);
          iVar6 = iVar6 + -1;
        } while (iVar6 != 0);
      }
      uVar2 = param_1 & 7;
      if (uVar2 != 0) {
        bVar3 = *param_6;
        param_6 = param_6 + 1;
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          uVar1 = param_4;
          if ((bVar3 & 0x80) == 0) {
            uVar1 = param_5;
          }
          *puVar7 = uVar1;
          puVar7 = puVar7 + 1;
          bVar3 = bVar3 << 1;
        }
      }
      param_7 = param_7 + param_3;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

