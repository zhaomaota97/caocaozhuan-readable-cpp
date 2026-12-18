/* Ghidra pseudocode, not original source. Address: 0047d3eb */

void __cdecl FUN_0047d3eb(int param_1,int param_2)

{
  int iVar1;
  byte *pbVar2;
  byte bVar3;
  int iVar4;
  int iVar5;
  
  iVar4 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  iVar5 = param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  if (iVar4 < (int)(&DAT_004bd120)[DAT_004bd044 * 4]) {
    return;
  }
  if ((int)(&DAT_004bd128)[DAT_004bd044 * 4] < iVar4) {
    return;
  }
  if (iVar5 < *(int *)(&DAT_004bd124 + DAT_004bd044 * 0x10)) {
    return;
  }
  if ((int)(&DAT_004bd12c)[DAT_004bd044 * 4] < iVar5) {
    return;
  }
  pbVar2 = (byte *)FUN_0047d308(iVar4,iVar5);
  iVar1 = (&DAT_004ba3e0)[DAT_004bd044];
  if (iVar1 == 0) {
LAB_0047d4a5:
    bVar3 = *(byte *)(&DAT_004b9c70 + DAT_004bd044);
  }
  else if (iVar1 == 1) {
    *pbVar2 = *pbVar2 ^ *(byte *)(&DAT_004b9c70 + DAT_004bd044);
    if ((&DAT_004b88b8)[DAT_004bd044] == 7) goto LAB_0047d4ad;
    bVar3 = *pbVar2 & 0xf | 0x10;
  }
  else {
    if (iVar1 == 2) {
      *pbVar2 = *pbVar2 & *(byte *)(&DAT_004b9c70 + DAT_004bd044);
      goto LAB_0047d4ad;
    }
    if (iVar1 == 3) {
      *pbVar2 = *pbVar2 | *(byte *)(&DAT_004b9c70 + DAT_004bd044);
      goto LAB_0047d4ad;
    }
    if (iVar1 == 4) goto LAB_0047d4a5;
    if (iVar1 != 5) goto LAB_0047d4ad;
    bVar3 = *(byte *)(&DAT_004b93b8 + DAT_004bd044);
  }
  *pbVar2 = bVar3;
LAB_0047d4ad:
  FUN_0047c883(iVar4,iVar5,1,1);
  return;
}

