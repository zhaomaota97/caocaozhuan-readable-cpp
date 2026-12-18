/* Ghidra pseudocode, not original source. Address: 00481df0 */

void __cdecl
FUN_00481df0(PEXCEPTION_RECORD param_1,PVOID param_2,undefined4 param_3,undefined4 param_4,
            int param_5,char param_6,PVOID param_7,PVOID param_8)

{
  byte bVar1;
  PEXCEPTION_RECORD pEVar2;
  bool bVar3;
  undefined3 extraout_var;
  byte *pbVar4;
  int iVar5;
  int *piVar6;
  int iVar7;
  byte *pbVar8;
  byte *pbVar9;
  uint local_20;
  int *local_1c;
  int local_18;
  int local_14;
  int local_10;
  uint local_c;
  int *local_8;
  int local_4;
  
  iVar7 = *(int *)((int)param_2 + 8);
  local_10 = iVar7;
  if ((iVar7 < -1) || (*(int *)(param_5 + 4) <= iVar7)) {
    FUN_00482800();
  }
  pEVar2 = DAT_004bcca4;
  if (param_1->ExceptionCode == 0xe06d7363) {
    if (((param_1->NumberParameters == 3) && (param_1->ExceptionInformation[0] == 0x19930520)) &&
       (param_1->ExceptionInformation[2] == 0)) {
      if (DAT_004bcca4 == (PEXCEPTION_RECORD)0x0) {
        return;
      }
      param_1 = DAT_004bcca4;
      param_3 = DAT_004bcca8;
      bVar3 = FUN_00483e20(DAT_004bcca4,1);
      if (CONCAT31(extraout_var,bVar3) == 0) {
        FUN_00482800();
      }
      if (pEVar2->ExceptionCode != 0xe06d7363) goto LAB_0048205b;
      if (((pEVar2->NumberParameters == 3) && (pEVar2->ExceptionInformation[0] == 0x19930520)) &&
         (pEVar2->ExceptionInformation[2] == 0)) {
        FUN_00482800();
      }
    }
    if (((param_1->ExceptionCode == 0xe06d7363) && (param_1->NumberParameters == 3)) &&
       (param_1->ExceptionInformation[0] == 0x19930520)) {
      local_1c = (int *)FUN_00480e70(param_5,(int)param_7,iVar7,&local_20,&local_c);
      if (local_20 < local_c) {
        do {
          if ((*local_1c <= iVar7) && (iVar7 <= local_1c[1])) {
            local_14 = local_1c[3];
            pbVar9 = (byte *)local_1c[4];
            if (0 < local_14) {
              piVar6 = *(int **)(param_1->ExceptionInformation[2] + 0xc);
              local_8 = piVar6 + 1;
              local_4 = *piVar6;
              do {
                local_18 = local_4;
                if (0 < local_4) {
                  iVar7 = *(int *)(pbVar9 + 4);
                  piVar6 = local_8;
                  do {
                    if ((iVar7 == 0) || (pbVar4 = (byte *)(iVar7 + 8), *(char *)(iVar7 + 8) == '\0')
                       ) {
LAB_00481fb4:
                      bVar3 = true;
                    }
                    else {
                      iVar5 = *(int *)((byte *)*piVar6 + 4);
                      if (iVar7 == iVar5) {
LAB_00481f8f:
                        if (((((*(byte *)*piVar6 & 2) == 0) || ((*pbVar9 & 8) != 0)) &&
                            (((*(uint *)param_1->ExceptionInformation[2] & 1) == 0 ||
                             ((*pbVar9 & 1) != 0)))) &&
                           (((*(uint *)param_1->ExceptionInformation[2] & 2) == 0 ||
                            ((*pbVar9 & 2) != 0)))) goto LAB_00481fb4;
                        bVar3 = false;
                      }
                      else {
                        pbVar8 = (byte *)(iVar5 + 8);
                        do {
                          bVar1 = *pbVar4;
                          bVar3 = bVar1 < *pbVar8;
                          if (bVar1 != *pbVar8) {
LAB_00481f72:
                            iVar5 = (1 - (uint)bVar3) - (uint)(bVar3 != 0);
                            goto LAB_00481f77;
                          }
                          if (bVar1 == 0) break;
                          bVar1 = pbVar4[1];
                          bVar3 = bVar1 < pbVar8[1];
                          if (bVar1 != pbVar8[1]) goto LAB_00481f72;
                          pbVar4 = pbVar4 + 2;
                          pbVar8 = pbVar8 + 2;
                        } while (bVar1 != 0);
                        iVar5 = 0;
LAB_00481f77:
                        if (iVar5 == 0) goto LAB_00481f8f;
                        bVar3 = false;
                      }
                    }
                    if (bVar3) {
                      FUN_00482250(param_1,param_2,param_3,param_4,param_5,pbVar9,(byte *)*piVar6,
                                   local_1c,(int)param_7,param_8);
                      iVar7 = local_10;
                      goto LAB_00482024;
                    }
                    piVar6 = piVar6 + 1;
                    local_18 = local_18 + -1;
                  } while (0 < local_18);
                }
                local_14 = local_14 + -1;
                pbVar9 = pbVar9 + 0x10;
                iVar7 = local_10;
              } while (0 < local_14);
            }
          }
LAB_00482024:
          local_20 = local_20 + 1;
          local_1c = local_1c + 5;
        } while (local_20 < local_c);
      }
      if (param_6 == '\0') {
        return;
      }
      FUN_00482670((int)param_1);
      return;
    }
  }
LAB_0048205b:
  if (param_6 != '\0') {
    FUN_00482770();
    return;
  }
  FUN_004820a0(param_1,param_2,param_3,param_4,param_5,iVar7,param_7,param_8);
  return;
}

