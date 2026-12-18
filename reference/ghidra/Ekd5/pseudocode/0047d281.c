/* Ghidra pseudocode, not original source. Address: 0047d281 */

void __cdecl FUN_0047d281(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  int iVar4;
  int iVar5;
  
  iVar2 = DAT_004bd044;
  iVar4 = (&DAT_004b8598)[DAT_004bd044 * 2];
  iVar5 = param_1 + iVar4;
  iVar3 = DAT_004bd044 * 0x10;
  iVar1 = DAT_004bd044 * 4;
  (&DAT_004bd120)[iVar1] = iVar5;
  if (iVar5 < 0) {
    (&DAT_004bd120)[iVar1] = 0;
  }
  iVar4 = iVar4 + param_3;
  iVar5 = (&DAT_004b9220)[iVar2];
  (&DAT_004bd128)[iVar2 * 4] = iVar4;
  if (iVar5 + -1 < iVar4) {
    (&DAT_004bd128)[iVar2 * 4] = iVar5 + -1;
  }
  iVar5 = (&DAT_004b859c)[iVar2 * 2];
  iVar4 = param_2 + iVar5;
  *(int *)(&DAT_004bd124 + iVar3) = iVar4;
  if (iVar4 < 0) {
    *(int *)(&DAT_004bd124 + iVar3) = 0;
  }
  iVar4 = (&DAT_004b9ae0)[iVar2];
  iVar5 = iVar5 + param_4;
  (&DAT_004bd12c)[iVar2 * 4] = iVar5;
  if (iVar4 + -1 < iVar5) {
    (&DAT_004bd12c)[iVar2 * 4] = iVar4 + -1;
  }
  return;
}

