/* Ghidra pseudocode, not original source. Address: 0047f83b */

void __cdecl
FUN_0047f83b(uint param_1,int param_2,int param_3,undefined1 param_4,undefined4 param_5,
            byte *param_6,undefined1 *param_7)

{
  byte bVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  undefined1 *puVar5;
  int iVar6;
  
  if (0 < param_2) {
    iVar3 = (int)param_1 >> 3;
    do {
      puVar5 = param_7;
      if ((iVar3 != 0) && (iVar4 = iVar3, 0 < iVar3)) {
        do {
          bVar1 = *param_6;
          param_6 = param_6 + 1;
          iVar6 = 8;
          do {
            if ((bVar1 & 0x80) != 0) {
              *puVar5 = param_4;
            }
            puVar5 = puVar5 + 1;
            bVar1 = bVar1 << 1;
            iVar6 = iVar6 + -1;
          } while (iVar6 != 0);
          iVar4 = iVar4 + -1;
        } while (iVar4 != 0);
      }
      uVar2 = param_1 & 7;
      if (uVar2 != 0) {
        bVar1 = *param_6;
        param_6 = param_6 + 1;
        for (; uVar2 != 0; uVar2 = uVar2 - 1) {
          if ((bVar1 & 0x80) != 0) {
            *puVar5 = param_4;
          }
          puVar5 = puVar5 + 1;
          bVar1 = bVar1 << 1;
        }
      }
      param_7 = param_7 + param_3;
      param_2 = param_2 + -1;
    } while (param_2 != 0);
  }
  return;
}

