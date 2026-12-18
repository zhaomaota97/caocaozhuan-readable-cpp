/* Ghidra pseudocode, not original source. Address: 0047dc50 */

void __cdecl FUN_0047dc50(int *param_1)

{
  int iVar1;
  byte *pbVar2;
  byte bVar3;
  size_t sVar4;
  int iVar5;
  size_t sVar6;
  int iVar7;
  int local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  size_t local_8;
  
  iVar1 = FUN_0047d689(&local_1c,param_1,&DAT_004bd120 + DAT_004bd044 * 4);
  if (iVar1 == 0) {
    return;
  }
  sVar6 = (local_14 - local_1c) + 1;
  iVar7 = (local_10 - local_18) + 1;
  pbVar2 = (byte *)FUN_0047d308(local_1c,local_18);
  bVar3 = *(byte *)(&DAT_004b9c70 + DAT_004bd044);
  local_c = *(int *)(&DAT_004ba570 + DAT_004bd044 * 4);
  iVar1 = (&DAT_004ba3e0)[DAT_004bd044];
  iVar5 = local_c - sVar6;
  if (iVar1 != 0) {
    if (iVar1 == 1) {
      iVar1 = iVar7;
      if (0 < iVar7) {
        do {
          local_c = iVar1;
          sVar4 = sVar6;
          if (0 < (int)sVar6) {
            do {
              local_8 = sVar4;
              *pbVar2 = *pbVar2 ^ bVar3;
              if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
                *pbVar2 = *pbVar2 & 0xf | 0x10;
              }
              pbVar2 = pbVar2 + 1;
              local_8 = local_8 - 1;
              sVar4 = local_8;
            } while (local_8 != 0);
          }
          pbVar2 = pbVar2 + iVar5;
          iVar1 = local_c + -1;
        } while (local_c + -1 != 0);
        local_c = 0;
      }
      goto LAB_0047dd7a;
    }
    if (iVar1 == 2) {
      sVar4 = iVar7;
      if (0 < iVar7) {
        do {
          local_8 = sVar4;
          sVar4 = sVar6;
          if (0 < (int)sVar6) {
            do {
              *pbVar2 = *pbVar2 & bVar3;
              pbVar2 = pbVar2 + 1;
              sVar4 = sVar4 - 1;
            } while (sVar4 != 0);
          }
          pbVar2 = pbVar2 + iVar5;
          sVar4 = local_8 + -1;
        } while (local_8 + -1 != 0);
        local_8 = 0;
      }
      goto LAB_0047dd7a;
    }
    if (iVar1 == 3) {
      sVar4 = iVar7;
      if (0 < iVar7) {
        do {
          local_8 = sVar4;
          sVar4 = sVar6;
          if (0 < (int)sVar6) {
            do {
              *pbVar2 = *pbVar2 | bVar3;
              pbVar2 = pbVar2 + 1;
              sVar4 = sVar4 - 1;
            } while (sVar4 != 0);
          }
          pbVar2 = pbVar2 + iVar5;
          sVar4 = local_8 + -1;
        } while (local_8 + -1 != 0);
        local_8 = 0;
      }
      goto LAB_0047dd7a;
    }
    if (iVar1 != 4) {
      if (iVar1 != 5) goto LAB_0047dd7a;
      bVar3 = *(byte *)(&DAT_004b93b8 + DAT_004bd044);
    }
  }
  FUN_0047f61d(sVar6,iVar7,local_c,bVar3,pbVar2);
LAB_0047dd7a:
  FUN_0047c883(local_1c,local_18,sVar6,iVar7);
  return;
}

