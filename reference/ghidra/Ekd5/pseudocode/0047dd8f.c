/* Ghidra pseudocode, not original source. Address: 0047dd8f */

void __cdecl FUN_0047dd8f(int *param_1)

{
  int iVar1;
  byte *pbVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  uint local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  iVar1 = FUN_0047d689((int *)&local_1c,param_1,&DAT_004bd120 + DAT_004bd044 * 4);
  if (iVar1 == 0) {
    return;
  }
  iVar3 = (local_14 - local_1c) + 1;
  local_8 = (local_10 - local_18) + 1;
  local_c = iVar3;
  pbVar2 = (byte *)FUN_0047d308(local_1c,local_18);
  iVar1 = (&DAT_004ba3e0)[DAT_004bd044];
  iVar3 = *(int *)(&DAT_004ba570 + DAT_004bd044 * 4) - iVar3;
  iVar5 = local_18;
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      for (; iVar5 <= local_10; iVar5 = iVar5 + 1) {
        iVar1 = iVar5 % DAT_004bd760;
        if ((int)local_1c <= local_14) {
          uVar4 = local_1c;
          do {
            *pbVar2 = *pbVar2 ^ (&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)];
            if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
              *pbVar2 = *pbVar2 & 0xf | 0x10;
            }
            pbVar2 = pbVar2 + 1;
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 <= local_14);
        }
        pbVar2 = pbVar2 + iVar3;
      }
      goto LAB_0047de19;
    }
    if (iVar1 == 2) {
      for (; iVar5 <= local_10; iVar5 = iVar5 + 1) {
        iVar1 = iVar5 % DAT_004bd760;
        if ((int)local_1c <= local_14) {
          uVar4 = local_1c;
          do {
            *pbVar2 = *pbVar2 & (&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)];
            pbVar2 = pbVar2 + 1;
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 <= local_14);
        }
        pbVar2 = pbVar2 + iVar3;
      }
      goto LAB_0047de19;
    }
    if (iVar1 == 3) {
      for (; iVar5 <= local_10; iVar5 = iVar5 + 1) {
        iVar1 = iVar5 % DAT_004bd760;
        if ((int)local_1c <= local_14) {
          uVar4 = local_1c;
          do {
            *pbVar2 = *pbVar2 | (&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)];
            pbVar2 = pbVar2 + 1;
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 <= local_14);
        }
        pbVar2 = pbVar2 + iVar3;
      }
      goto LAB_0047de19;
    }
    if (iVar1 == 4) {
      for (; iVar5 <= local_10; iVar5 = iVar5 + 1) {
        iVar1 = iVar5 % DAT_004bd760;
        if ((int)local_1c <= local_14) {
          uVar4 = local_1c;
          do {
            if ((&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)] != 0) {
              *pbVar2 = (&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)];
            }
            pbVar2 = pbVar2 + 1;
            uVar4 = uVar4 + 1;
          } while ((int)uVar4 <= local_14);
        }
        pbVar2 = pbVar2 + iVar3;
      }
      goto LAB_0047de19;
    }
    if (iVar1 != 5) goto LAB_0047de19;
  }
  for (; iVar5 <= local_10; iVar5 = iVar5 + 1) {
    iVar1 = iVar5 % DAT_004bd760;
    if ((int)local_1c <= local_14) {
      uVar4 = local_1c;
      do {
        *pbVar2 = (&DAT_004bd060)[iVar1 * 8 + (uVar4 & 7)];
        pbVar2 = pbVar2 + 1;
        uVar4 = uVar4 + 1;
      } while ((int)uVar4 <= local_14);
    }
    pbVar2 = pbVar2 + iVar3;
  }
LAB_0047de19:
  FUN_0047c883(local_1c,local_18,local_c,local_8);
  return;
}

