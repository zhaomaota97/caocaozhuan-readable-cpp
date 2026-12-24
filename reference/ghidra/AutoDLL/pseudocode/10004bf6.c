/* Ghidra pseudocode, not original source. Address: 10004bf6 */


void __cdecl
FUN_10004bf6(EHExceptionRecord *param_1,EHRegistrationNode *param_2,undefined4 param_3,void *param_4
            ,_s_FuncInfo *param_5,char param_6,int param_7,EHRegistrationNode *param_8)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  uint uVar4;
  EHRegistrationNode *pEVar5;
  byte *pbVar6;
  _s_FuncInfo *p_Var7;
  int iVar8;
  int *piVar9;
  int *piVar10;
  int local_68 [4];
  uint *local_58;
  uint local_54;
  uint uStack_50;
  uint uStack_4c;
  uint uStack_48;
  int *local_44;
  _s_FuncInfo *local_40 [2];
  _s_FuncInfo *local_38;
  _s_FuncInfo *local_34;
  undefined4 local_30;
  int *local_2c;
  int local_28;
  int *local_24;
  int local_20;
  uint local_1c;
  uint *local_18;
  int local_14;
  _s_FuncInfo *local_10;
  int local_c;
  undefined4 local_8;
  
  local_14 = 0;
  local_1c = local_1c & 0xffffff00;
  local_c = __FrameHandler3::GetCurrentState(param_2,param_4,param_5);
  if ((local_c < -1) || (param_5->maxState <= local_c)) goto LAB_10004f93;
  if (((*(int *)param_1 == -0x1f928c9d) && (*(int *)(param_1 + 0x10) == 3)) &&
     ((((*(int *)(param_1 + 0x14) == 0x19930520 || (*(int *)(param_1 + 0x14) == 0x19930521)) ||
       (*(int *)(param_1 + 0x14) == 0x19930522)) && (iVar8 = 0, *(int *)(param_1 + 0x1c) == 0)))) {
    iVar2 = ___vcrt_getptd();
    if (*(int *)(iVar2 + 0x10) == 0) {
      return;
    }
    iVar2 = ___vcrt_getptd();
    param_1 = *(EHExceptionRecord **)(iVar2 + 0x10);
    iVar2 = ___vcrt_getptd();
    local_1c = CONCAT31(local_1c._1_3_,1);
    local_8 = *(undefined4 *)(iVar2 + 0x14);
    if ((param_1 == (EHExceptionRecord *)0x0) ||
       ((((*(int *)param_1 == -0x1f928c9d && (*(int *)(param_1 + 0x10) == 3)) &&
         ((*(int *)(param_1 + 0x14) == 0x19930520 ||
          ((*(int *)(param_1 + 0x14) == 0x19930521 || (*(int *)(param_1 + 0x14) == 0x19930522))))))
        && (*(int *)(param_1 + 0x1c) == 0)))) goto LAB_10004f93;
    iVar2 = ___vcrt_getptd();
    if (*(int *)(iVar2 + 0x1c) != 0) {
      iVar2 = ___vcrt_getptd();
      local_10 = *(_s_FuncInfo **)(iVar2 + 0x1c);
      iVar2 = ___vcrt_getptd();
      *(undefined4 *)(iVar2 + 0x1c) = 0;
      uVar3 = FUN_10005621((int)param_1,(int *)local_10);
      p_Var7 = local_10;
      if ((char)uVar3 == '\0') {
        if (0 < (int)local_10->magicNumber_and_bbtFlags) {
          do {
            bVar1 = type_info::operator==
                              (*(type_info **)(iVar8 + 4 + p_Var7->maxState),
                               (type_info *)&std::bad_exception::RTTI_Type_Descriptor);
            if (bVar1) {
              FUN_100045be((int *)param_1);
              FUN_10005283(local_40);
              FUN_100047f6((int *)local_40,&DAT_1001c984);
              param_5 = p_Var7;
              goto LAB_10004f53;
            }
            iVar8 = iVar8 + 0x10;
            local_14 = local_14 + 1;
          } while (local_14 < (int)p_Var7->magicNumber_and_bbtFlags);
        }
        goto LAB_10004f2e;
      }
    }
  }
  else {
    local_8 = param_3;
  }
  local_34 = param_5;
  local_30 = 0;
  if (((*(int *)param_1 == -0x1f928c9d) && (*(int *)(param_1 + 0x10) == 3)) &&
     ((*(int *)(param_1 + 0x14) == 0x19930520 ||
      ((*(int *)(param_1 + 0x14) == 0x19930521 || (*(int *)(param_1 + 0x14) == 0x19930522)))))) {
    if (param_5->nTryBlocks != 0) {
      FUN_10003faa(&local_44,&local_34,local_c,param_4,(int)param_5,param_7);
      local_2c = local_44;
      local_10 = local_40[0];
      if (local_40[0] < local_38) {
        local_20 = (int)local_40[0] * 0x14;
        p_Var7 = local_40[0];
        do {
          iVar2 = local_c;
          piVar9 = (int *)(*(int *)(*local_2c + 0x10) + local_20);
          piVar10 = local_68;
          local_10 = p_Var7;
          for (iVar8 = 5; iVar8 != 0; iVar8 = iVar8 + -1) {
            *piVar10 = *piVar9;
            piVar9 = piVar9 + 1;
            piVar10 = piVar10 + 1;
          }
          if (((local_68[0] <= iVar2) && (iVar2 <= local_68[1])) && (local_14 = 0, local_68[3] != 0)
             ) {
            pbVar6 = *(byte **)(param_1 + 0x1c);
            local_28 = **(int **)(pbVar6 + 0xc);
            local_24 = *(int **)(pbVar6 + 0xc) + 1;
            local_18 = local_58;
            do {
              local_54 = *local_18;
              uStack_50 = local_18[1];
              uStack_4c = local_18[2];
              uStack_48 = local_18[3];
              piVar9 = local_24;
              p_Var7 = local_10;
              for (iVar8 = local_28; local_10 = p_Var7, 0 < iVar8; iVar8 = iVar8 + -1) {
                iVar2 = FID_conflict____TypeMatch((byte *)&local_54,(byte *)*piVar9,pbVar6);
                if (iVar2 != 0) {
                  FUN_10004b75(param_1,param_2,local_8,param_4,param_5,&local_54,(byte *)*piVar9,
                               local_68,param_7,param_8);
                  p_Var7 = local_10;
                  goto LAB_10004e7c;
                }
                pbVar6 = *(byte **)(param_1 + 0x1c);
                piVar9 = piVar9 + 1;
                p_Var7 = local_10;
              }
              local_14 = local_14 + 1;
              local_18 = local_18 + 4;
            } while (local_14 != local_68[3]);
          }
LAB_10004e7c:
          p_Var7 = (_s_FuncInfo *)((int)&p_Var7->magicNumber_and_bbtFlags + 1);
          local_20 = local_20 + 0x14;
          local_10 = p_Var7;
        } while (p_Var7 < local_38);
      }
    }
    if (param_6 != '\0') {
      FUN_100045be((int *)param_1);
    }
    if (0x19930520 < (param_5->magicNumber_and_bbtFlags & 0x1fffffff)) {
      uVar4 = (uint)param_5->EHFlags >> 2;
      if (param_5->pESTypeList == (ESTypeList *)0x0) {
        if (((uVar4 & 1) != 0) && (param_7 == 0)) {
LAB_10004ed2:
          iVar8 = ___vcrt_getptd();
          *(EHExceptionRecord **)(iVar8 + 0x10) = param_1;
          iVar8 = ___vcrt_getptd();
          *(undefined4 *)(iVar8 + 0x14) = local_8;
LAB_10004f2e:
                    /* WARNING: Subroutine does not return */
          FUN_10009c65();
        }
      }
      else {
        if ((uVar4 & 1) != 0) goto LAB_10004ed2;
        uVar3 = FUN_10005621((int)param_1,&param_5->pESTypeList->nCount);
        if ((char)uVar3 == '\0') {
LAB_10004f53:
          iVar8 = ___vcrt_getptd();
          *(EHExceptionRecord **)(iVar8 + 0x10) = param_1;
          iVar8 = ___vcrt_getptd();
          *(undefined4 *)(iVar8 + 0x14) = local_8;
          pEVar5 = param_2;
          if (param_8 != (EHRegistrationNode *)0x0) {
            pEVar5 = param_8;
          }
          _UnwindNestedFrames(pEVar5,param_1);
          __FrameHandler3::FrameUnwindToEmptyState(param_2,param_4,param_5);
          uVar3 = FUN_100056de((int)param_5);
          FUN_1000548f(uVar3);
          goto LAB_10004f93;
        }
      }
    }
  }
  else if (param_5->nTryBlocks != 0) {
    if (param_6 != '\0') goto LAB_10004f93;
    FUN_10004f99(param_1,param_2,local_8,param_4,param_5,local_c,param_7,param_8);
  }
  iVar8 = ___vcrt_getptd();
  if (*(int *)(iVar8 + 0x1c) == 0) {
    return;
  }
LAB_10004f93:
                    /* WARNING: Subroutine does not return */
  _abort();
}

