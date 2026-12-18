/* Ghidra pseudocode, not original source. Address: 00436586 */

char __thiscall FUN_00436586(void *this,byte *param_1,uint param_2,byte param_3,char param_4)

{
  char cVar1;
  undefined3 extraout_var;
  undefined3 uVar3;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined4 uVar2;
  uint uVar4;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  undefined4 extraout_ECX_05;
  undefined4 extraout_ECX_06;
  undefined4 extraout_ECX_07;
  undefined4 extraout_ECX_08;
  undefined4 extraout_ECX_09;
  undefined4 extraout_ECX_10;
  undefined4 extraout_ECX_11;
  undefined3 extraout_var_03;
  undefined4 extraout_ECX_12;
  undefined3 extraout_var_04;
  undefined4 extraout_ECX_13;
  undefined4 extraout_ECX_14;
  undefined4 extraout_ECX_15;
  undefined4 extraout_ECX_16;
  undefined4 extraout_ECX_17;
  undefined4 extraout_ECX_18;
  undefined4 extraout_ECX_19;
  undefined4 extraout_ECX_20;
  undefined4 extraout_ECX_21;
  byte bVar5;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  undefined4 extraout_EDX_06;
  undefined4 extraout_EDX_07;
  undefined4 extraout_EDX_08;
  undefined4 extraout_EDX_09;
  uint extraout_EDX_10;
  uint extraout_EDX_11;
  uint extraout_EDX_12;
  undefined4 extraout_EDX_13;
  undefined4 extraout_EDX_14;
  undefined4 extraout_EDX_15;
  undefined4 extraout_EDX_16;
  uint uVar6;
  undefined4 extraout_EDX_17;
  undefined4 extraout_EDX_18;
  undefined4 extraout_EDX_19;
  undefined4 extraout_EDX_20;
  undefined4 extraout_EDX_21;
  undefined4 extraout_EDX_22;
  undefined4 extraout_EDX_23;
  undefined4 extraout_EDX_24;
  undefined8 uVar7;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_34;
  uint local_30;
  uint local_2c;
  char *local_18;
  uint local_10;
  uint local_c;
  undefined1 local_8 [4];
  
  cVar1 = -1;
  FUN_00418cd0(local_8,0xff,0xff);
  if ((param_2 & 0xff) == 0xff) {
    cVar1 = -1;
  }
  else {
    if (param_4 == '\0') {
      DAT_004b2c34 = &DAT_004ac748;
    }
    if ((param_3 & 1) != 0) {
      FUN_00437a04(*param_1,param_1[1],*(byte *)((int)this + 4),(uint)param_3,param_4);
    }
    uVar4 = param_2 & 0x7f;
    switch(uVar4) {
    case 0:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      break;
    case 1:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      break;
    case 2:
      uVar2 = FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437a04(*param_1 - 2,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 + 2,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1,param_1[1] - 2,*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      break;
    case 3:
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      uVar3 = extraout_var;
      for (bVar5 = 0; uVar4 = (uint)bVar5, uVar4 < 3; bVar5 = bVar5 + 1) {
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 2,*(byte *)((int)this + 4),
                     CONCAT31(uVar3,param_3),param_4);
        uVar2 = FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 2,*(byte *)((int)this + 4),
                             CONCAT31((int3)((uint)extraout_ECX_00 >> 8),param_3),param_4);
        uVar3 = (undefined3)((uint)uVar2 >> 8);
      }
      bVar5 = 0;
      while (bVar5 < 3) {
        FUN_00437a04(*param_1 + 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 - 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_00 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_ECX_01 >> 8),bVar5);
        uVar3 = extraout_var_00;
      }
      FUN_00437a04(*param_1 - 3,param_1[1],*(byte *)((int)this + 4),CONCAT31(uVar3,param_3),param_4)
      ;
      FUN_00437a04(*param_1 + 3,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_01 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1,param_1[1] - 3,*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_02 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 3,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      break;
    case 4:
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      uVar3 = extraout_var_01;
      for (bVar5 = 0; uVar4 = (uint)bVar5, uVar4 < 3; bVar5 = bVar5 + 1) {
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 2,*(byte *)((int)this + 4),
                     CONCAT31(uVar3,param_3),param_4);
        uVar2 = FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 2,*(byte *)((int)this + 4),
                             CONCAT31((int3)((uint)extraout_ECX_03 >> 8),param_3),param_4);
        uVar3 = (undefined3)((uint)uVar2 >> 8);
      }
      bVar5 = 0;
      while (uVar6 = (uint)bVar5, uVar6 < 3) {
        FUN_00437a04(*param_1 + 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 - 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_02 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_ECX_04 >> 8),bVar5);
      }
      bVar5 = 0;
      while (uVar4 = (uint)bVar5, uVar4 < 3) {
        uVar2 = FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 3,*(byte *)((int)this + 4),
                             CONCAT31((int3)(uVar6 >> 8),param_3),param_4);
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 3,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar6 = CONCAT31((int3)((uint)extraout_EDX_03 >> 8),bVar5);
      }
      bVar5 = 0;
      while (bVar5 < 3) {
        FUN_00437a04(*param_1 + 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        uVar7 = FUN_00437a04(*param_1 - 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                             CONCAT31((int3)((uint)extraout_ECX_05 >> 8),param_3),param_4);
        uVar6 = (uint)((ulonglong)uVar7 >> 0x20);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((ulonglong)uVar7 >> 8),bVar5);
      }
      FUN_00437a04(*param_1 - 2,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)(uVar6 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 + 2,param_1[1] + 2,*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_06 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 + 2,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 - 2,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_04 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 - 4,param_1[1],*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_07 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 + 4,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 4,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_05 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 4,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_ECX_08 >> 8),param_3),param_4);
      break;
    case 5:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437a04(*param_1 - 2,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_06 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 + 2,param_1[1],*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_09 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_07 >> 8),param_3),param_4);
      break;
    case 6:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437a04(*param_1 - 2,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_08 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 + 2,param_1[1],*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_10 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_09 >> 8),param_3),param_4);
      break;
    case 7:
      for (local_10 = 0xfffffffc; (int)local_10 < 5; local_10 = local_10 + 1) {
        for (local_c = 0xfffffffc; (int)local_c < 5; local_c = local_c + 1) {
          if ((int)local_10 < 0) {
            local_2c = -local_10;
          }
          else {
            local_2c = local_10;
            uVar4 = local_10;
          }
          if ((int)local_c < 0) {
            uVar4 = -local_c;
            local_30 = uVar4;
          }
          else {
            local_30 = local_c;
          }
          if (4 - local_2c == local_30) {
            FUN_00437a04(*param_1 + (char)local_c,param_1[1] + (char)local_10,
                         *(byte *)((int)this + 4),CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
            uVar4 = extraout_EDX_10;
          }
        }
      }
      break;
    case 8:
      for (local_10 = 0xfffffffc; (int)local_10 < 5; local_10 = local_10 + 1) {
        for (local_c = 0xfffffffc; (int)local_c < 5; local_c = local_c + 1) {
          if ((int)local_10 < 0) {
            local_34 = -local_10;
          }
          else {
            local_34 = local_10;
            uVar4 = local_10;
          }
          if ((int)local_c < 0) {
            uVar4 = -local_c;
            local_38 = uVar4;
          }
          else {
            local_38 = local_c;
          }
          if (4 - local_34 == local_38) {
            FUN_00437a04(*param_1 + (char)local_c,param_1[1] + (char)local_10,
                         *(byte *)((int)this + 4),CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
            uVar4 = extraout_EDX_11;
          }
        }
      }
      for (local_10 = 0xfffffffb; (int)local_10 < 6; local_10 = local_10 + 1) {
        for (local_c = 0xfffffffb; (int)local_c < 6; local_c = local_c + 1) {
          if ((int)local_10 < 0) {
            local_3c = -local_10;
          }
          else {
            local_3c = local_10;
            uVar4 = local_10;
          }
          if ((int)local_c < 0) {
            uVar4 = -local_c;
            local_40 = uVar4;
          }
          else {
            local_40 = local_c;
          }
          if (5 - local_3c == local_40) {
            FUN_00437a04(*param_1 + (char)local_c,param_1[1] + (char)local_10,
                         *(byte *)((int)this + 4),CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
            uVar4 = extraout_EDX_12;
          }
        }
      }
      break;
    case 9:
      uVar2 = FUN_00437a04(*param_1 - 2,param_1[1],*(byte *)((int)this + 4),(uint)param_3,param_4);
      FUN_00437a04(*param_1 + 2,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_13 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_ECX_11 >> 8),param_3),param_4);
      break;
    case 10:
      FUN_00437ce9(*(byte *)((int)this + 4),param_3,param_4);
      break;
    case 0xc:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      uVar3 = extraout_var_03;
      for (bVar5 = 0; uVar4 = (uint)bVar5, uVar4 < 3; bVar5 = bVar5 + 1) {
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 2,*(byte *)((int)this + 4),
                     CONCAT31(uVar3,param_3),param_4);
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 2,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_14 >> 8),param_3),param_4);
        uVar3 = (undefined3)((uint)extraout_ECX_12 >> 8);
      }
      bVar5 = 0;
      while (bVar5 < 3) {
        uVar2 = FUN_00437a04(*param_1 + 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                             CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 - 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_EDX_15 >> 8),bVar5);
        uVar3 = extraout_var_04;
      }
      uVar2 = FUN_00437a04(*param_1 - 3,param_1[1],*(byte *)((int)this + 4),CONCAT31(uVar3,param_3),
                           param_4);
      FUN_00437a04(*param_1 + 3,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 3,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_16 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 3,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_ECX_13 >> 8),param_3),param_4);
      break;
    case 0xd:
      FUN_00437bfa(param_1,param_3,param_4,*(byte *)((int)this + 4));
      FUN_00437c7a((char *)param_1,param_3,param_4,*(byte *)((int)this + 4));
      uVar3 = extraout_var_02;
      for (bVar5 = 0; uVar4 = (uint)bVar5, uVar4 < 3; bVar5 = bVar5 + 1) {
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 2,*(byte *)((int)this + 4),
                     CONCAT31(uVar3,param_3),param_4);
        uVar2 = FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 2,*(byte *)((int)this + 4),
                             CONCAT31((int3)((uint)extraout_ECX_14 >> 8),param_3),param_4);
        uVar3 = (undefined3)((uint)uVar2 >> 8);
      }
      bVar5 = 0;
      while (uVar6 = (uint)bVar5, uVar6 < 3) {
        FUN_00437a04(*param_1 + 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 - 2,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_17 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_ECX_15 >> 8),bVar5);
      }
      bVar5 = 0;
      while (uVar4 = (uint)bVar5, uVar4 < 3) {
        uVar2 = FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 3,*(byte *)((int)this + 4),
                             CONCAT31((int3)(uVar6 >> 8),param_3),param_4);
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 3,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar6 = CONCAT31((int3)((uint)extraout_EDX_18 >> 8),bVar5);
      }
      bVar5 = 0;
      while (bVar5 < 3) {
        FUN_00437a04(*param_1 + 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        uVar7 = FUN_00437a04(*param_1 - 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                             CONCAT31((int3)((uint)extraout_ECX_16 >> 8),param_3),param_4);
        uVar6 = (uint)((ulonglong)uVar7 >> 0x20);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((ulonglong)uVar7 >> 8),bVar5);
      }
      FUN_00437a04(*param_1 - 2,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)(uVar6 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 + 2,param_1[1] + 2,*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_17 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 + 2,param_1[1] - 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 - 2,param_1[1] + 2,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_19 >> 8),param_3),param_4);
      uVar2 = FUN_00437a04(*param_1 - 4,param_1[1],*(byte *)((int)this + 4),
                           CONCAT31((int3)((uint)extraout_ECX_18 >> 8),param_3),param_4);
      FUN_00437a04(*param_1 + 4,param_1[1],*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] - 4,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_EDX_20 >> 8),param_3),param_4);
      FUN_00437a04(*param_1,param_1[1] + 4,*(byte *)((int)this + 4),
                   CONCAT31((int3)((uint)extraout_ECX_19 >> 8),param_3),param_4);
      break;
    case 0xe:
      bVar5 = 0;
      while (bVar5 < 3) {
        uVar2 = FUN_00437a04(*param_1 - 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                             CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 + 3,(param_1[1] - 1) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] - 3,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_ECX_20 >> 8),param_3),param_4);
        FUN_00437a04((*param_1 - 1) + bVar5,param_1[1] + 3,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_21 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_EDX_22 >> 8),bVar5);
      }
      break;
    case 0xf:
      bVar5 = 0;
      while (bVar5 < 5) {
        uVar2 = FUN_00437a04((*param_1 - 2) + bVar5,param_1[1] - 3,*(byte *)((int)this + 4),
                             CONCAT31((int3)(uVar4 >> 8),param_3),param_4);
        FUN_00437a04((*param_1 - 2) + bVar5,param_1[1] + 3,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)uVar2 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 - 3,(param_1[1] - 2) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_ECX_21 >> 8),param_3),param_4);
        FUN_00437a04(*param_1 + 3,(param_1[1] - 2) + bVar5,*(byte *)((int)this + 4),
                     CONCAT31((int3)((uint)extraout_EDX_23 >> 8),param_3),param_4);
        bVar5 = bVar5 + 1;
        uVar4 = CONCAT31((int3)((uint)extraout_EDX_24 >> 8),bVar5);
      }
    }
    if (param_4 == '\0') {
      *DAT_004b2c34 = 0xff;
      DAT_004b2c34 = DAT_004b2c34 + 1;
      for (local_18 = &DAT_004ac748;
          (*local_18 != -1 && ((cVar1 = *local_18, cVar1 == -1 || (cVar1 != DAT_004b2c28))));
          local_18 = local_18 + 1) {
      }
    }
    else {
      cVar1 = -1;
    }
  }
  return cVar1;
}

