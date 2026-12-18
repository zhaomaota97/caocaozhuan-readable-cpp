/* Ghidra pseudocode, not original source. Address: 0047d89b */

void __cdecl FUN_0047d89b(int *param_1)

{
  int iVar1;
  byte *pbVar2;
  uint uVar3;
  
  pbVar2 = (byte *)FUN_0047d308(*param_1,param_1[1]);
  iVar1 = (&DAT_004ba3e0)[DAT_004bd044];
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      uVar3 = 0;
      if (param_1[3] - param_1[1] < 0) {
        return;
      }
      do {
        *pbVar2 = *pbVar2 ^ (&DAT_004b78e8)[uVar3 & 0xf];
        if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
          *pbVar2 = *pbVar2 & 0xf | 0x10;
        }
        pbVar2 = pbVar2 + *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
        uVar3 = uVar3 + 1;
      } while ((int)uVar3 <= param_1[3] - param_1[1]);
      return;
    }
    if (iVar1 == 2) {
      uVar3 = 0;
      if (param_1[3] - param_1[1] < 0) {
        return;
      }
      do {
        *pbVar2 = *pbVar2 & (&DAT_004b78e8)[uVar3 & 0xf];
        pbVar2 = pbVar2 + *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
        uVar3 = uVar3 + 1;
      } while ((int)uVar3 <= param_1[3] - param_1[1]);
      return;
    }
    if (iVar1 == 3) {
      uVar3 = 0;
      if (param_1[3] - param_1[1] < 0) {
        return;
      }
      do {
        *pbVar2 = *pbVar2 | (&DAT_004b78e8)[uVar3 & 0xf];
        pbVar2 = pbVar2 + *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
        uVar3 = uVar3 + 1;
      } while ((int)uVar3 <= param_1[3] - param_1[1]);
      return;
    }
    if (iVar1 == 4) {
      uVar3 = 0;
      if (param_1[3] - param_1[1] < 0) {
        return;
      }
      do {
        if ((&DAT_004b78e8)[uVar3 & 0xf] != 0) {
          *pbVar2 = (&DAT_004b78e8)[uVar3 & 0xf];
        }
        pbVar2 = pbVar2 + *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
        uVar3 = uVar3 + 1;
      } while ((int)uVar3 <= param_1[3] - param_1[1]);
      return;
    }
    if (iVar1 != 5) {
      return;
    }
  }
  uVar3 = 0;
  if (-1 < param_1[3] - param_1[1]) {
    do {
      *pbVar2 = (&DAT_004b78e8)[uVar3 & 0xf];
      pbVar2 = pbVar2 + *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
      uVar3 = uVar3 + 1;
    } while ((int)uVar3 <= param_1[3] - param_1[1]);
  }
  return;
}

