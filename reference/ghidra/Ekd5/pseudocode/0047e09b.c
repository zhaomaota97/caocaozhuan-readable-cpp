/* Ghidra pseudocode, not original source. Address: 0047e09b */

void __cdecl FUN_0047e09b(byte *param_1,HGLOBAL param_2,uint param_3,int param_4,byte *param_5)

{
  byte *pbVar1;
  int iVar2;
  byte *pbVar3;
  int iVar4;
  uint uVar5;
  int iVar6;
  byte *local_24;
  int local_20;
  byte *local_1c;
  int local_18;
  int local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_24 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_20 = (int)param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  local_1c = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2] + (param_3 - 1);
  local_18 = (int)param_2 + (&DAT_004b859c)[DAT_004bd044 * 2] + param_4 + -1;
  iVar2 = FUN_0047d689(&local_14,(int *)&local_24,&DAT_004bd120 + DAT_004bd044 * 4);
  if (iVar2 == 0) {
    return;
  }
  if ((&DAT_004b88b8)[DAT_004bd044] == 7) {
    param_1 = param_5;
  }
  else {
    param_2 = GlobalAlloc(0,param_4 * param_3);
    param_1 = GlobalLock(param_2);
    FUN_0047f905(param_3,param_4,param_5,param_1);
  }
  pbVar3 = (byte *)FUN_0047d308(local_14,local_10);
  pbVar1 = param_1 + (((local_10 - local_20) * param_3 + local_14) - (int)local_24);
  iVar4 = DAT_004bd044 * 4;
  uVar5 = (local_c - local_14) + 1;
  iVar6 = (local_8 - local_10) + 1;
  iVar2 = (&DAT_004ba3e0)[DAT_004bd044];
  if (iVar2 != 0) {
    if (iVar2 == 1) {
      FUN_0047f6f7(uVar5,iVar6,*(int *)(&DAT_004ba570 + iVar4),param_3,pbVar1,pbVar3,
                   (&DAT_004b88b8)[DAT_004bd044]);
      goto LAB_0047e21b;
    }
    if (iVar2 == 2) {
      FUN_0047f677(uVar5,iVar6,*(int *)(&DAT_004ba570 + iVar4),param_3,pbVar1,pbVar3);
      goto LAB_0047e21b;
    }
    if (iVar2 == 3) {
      FUN_0047f6b7(uVar5,iVar6,*(int *)(&DAT_004ba570 + iVar4),param_3,pbVar1,pbVar3);
      goto LAB_0047e21b;
    }
    if (iVar2 == 4) {
      FUN_0047f740(uVar5,iVar6,*(int *)(&DAT_004ba570 + iVar4),param_3,pbVar1,pbVar3,
                   (&DAT_004b88b8)[DAT_004bd044]);
      goto LAB_0047e21b;
    }
    if (iVar2 != 5) goto LAB_0047e21b;
  }
  FUN_0047f649(uVar5,iVar6,*(int *)(&DAT_004ba570 + iVar4),param_3,(undefined4 *)pbVar1,
               (undefined4 *)pbVar3);
LAB_0047e21b:
  if ((&DAT_004b88b8)[DAT_004bd044] != 7) {
    GlobalUnlock(param_2);
    GlobalFree(param_2);
  }
  FUN_0047c883(local_14,local_10,uVar5,iVar6);
  return;
}

