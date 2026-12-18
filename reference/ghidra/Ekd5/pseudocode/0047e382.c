/* Ghidra pseudocode, not original source. Address: 0047e382 */

void __cdecl FUN_0047e382(byte *param_1,int param_2,uint param_3,int param_4,byte *param_5)

{
  int iVar1;
  uint uVar2;
  int iVar3;
  int iVar4;
  byte *pbVar5;
  byte *pbVar6;
  undefined1 uVar7;
  byte *local_2c;
  int local_28;
  byte *local_24;
  int local_20;
  byte *local_1c;
  int local_18;
  byte *local_14;
  int local_10;
  undefined1 *local_c;
  HGLOBAL local_8;
  
  uVar2 = param_3;
  local_2c = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2];
  local_28 = param_2 + (&DAT_004b859c)[DAT_004bd044 * 2];
  local_24 = param_1 + (&DAT_004b8598)[DAT_004bd044 * 2] + (param_3 - 1);
  local_20 = param_4 + param_2 + -1 + (&DAT_004b859c)[DAT_004bd044 * 2];
  iVar3 = FUN_0047d689((int *)&local_1c,(int *)&local_2c,&DAT_004bd120 + DAT_004bd044 * 4);
  if (iVar3 == 0) {
    return;
  }
  iVar3 = (&DAT_004b75c0)[DAT_004bd044];
  if (-1 < iVar3) {
    if (iVar3 < 4) {
      param_3 = (&DAT_004b80e8)[DAT_004bd044];
      param_2 = (&DAT_004b8408)[DAT_004bd044];
    }
    else if (iVar3 == 4) {
      param_3 = (&DAT_004b80e8)[DAT_004bd044];
      param_2 = 0;
    }
    else if (iVar3 == 5) {
      param_3 = (&DAT_004b8408)[DAT_004bd044];
      param_2 = (&DAT_004b80e8)[DAT_004bd044];
    }
  }
  param_1 = (byte *)FUN_0047d308((int)local_1c,local_18);
  pbVar6 = local_14 + (1 - (int)local_1c);
  iVar3 = (local_10 - local_18) + 1;
  uVar7 = (undefined1)param_3;
  if ((((local_18 == local_28) && (local_1c == local_2c)) && (local_10 == local_20)) &&
     (local_14 == local_24)) {
    iVar1 = (&DAT_004b75c0)[DAT_004bd044];
    if (iVar1 != 0) {
      if (iVar1 == 4) {
        FUN_0047f83b((uint)pbVar6,iVar3,*(int *)(&DAT_004ba570 + DAT_004bd044 * 4),uVar7,param_2,
                     param_5,param_1);
        goto LAB_0047e5d3;
      }
      if (iVar1 != 5) goto LAB_0047e49e;
    }
    FUN_0047f7c2((uint)pbVar6,iVar3,*(int *)(&DAT_004ba570 + DAT_004bd044 * 4),uVar7,(char)param_2,
                 param_5,param_1);
    goto LAB_0047e5d3;
  }
LAB_0047e49e:
  local_8 = GlobalAlloc(0,(uVar2 + 7) * param_4);
  local_c = GlobalLock(local_8);
  FUN_0047e621(uVar2,param_4,param_5,local_c,uVar7,(char)param_2);
  pbVar5 = local_c + (int)(local_1c + ((local_18 - local_28) * uVar2 - (int)local_2c));
  iVar4 = DAT_004bd044 * 4;
  iVar1 = (&DAT_004b75c0)[DAT_004bd044];
  if (iVar1 == 0) {
LAB_0047e5a6:
    FUN_0047f649((uint)pbVar6,iVar3,*(int *)(&DAT_004ba570 + iVar4),uVar2,(undefined4 *)pbVar5,
                 (undefined4 *)param_1);
  }
  else if (iVar1 == 1) {
    FUN_0047f6f7((int)pbVar6,iVar3,*(int *)(&DAT_004ba570 + iVar4),uVar2,pbVar5,param_1,
                 (&DAT_004b88b8)[DAT_004bd044]);
  }
  else if (iVar1 == 2) {
    FUN_0047f677((int)pbVar6,iVar3,*(int *)(&DAT_004ba570 + iVar4),uVar2,pbVar5,param_1);
  }
  else if (iVar1 == 3) {
    FUN_0047f6b7((int)pbVar6,iVar3,*(int *)(&DAT_004ba570 + iVar4),uVar2,pbVar5,param_1);
  }
  else if (iVar1 == 4) {
    iVar1 = *(int *)(&DAT_004ba570 + iVar4);
    param_4 = iVar3;
    if (0 < iVar3) {
      do {
        param_5 = pbVar6;
        if (0 < (int)pbVar6) {
          do {
            if (*pbVar5 != 0) {
              *param_1 = *pbVar5;
            }
            param_1 = param_1 + 1;
            pbVar5 = pbVar5 + 1;
            param_5 = param_5 + -1;
          } while (param_5 != (byte *)0x0);
        }
        param_1 = param_1 + (iVar1 - (int)pbVar6);
        pbVar5 = pbVar5 + (uVar2 - (int)pbVar6);
        param_4 = param_4 + -1;
      } while (param_4 != 0);
    }
  }
  else if (iVar1 == 5) goto LAB_0047e5a6;
  GlobalUnlock(local_8);
  GlobalFree(local_8);
LAB_0047e5d3:
  FUN_0047c883((int)local_1c,local_18,(int)pbVar6,iVar3);
  return;
}

