/* Ghidra pseudocode, not original source. Address: 10004f99 */


void __cdecl
FUN_10004f99(EHExceptionRecord *param_1,EHRegistrationNode *param_2,undefined4 param_3,void *param_4
            ,_s_FuncInfo *param_5,int param_6,int param_7,EHRegistrationNode *param_8)

{
  int iVar1;
  PVOID pvVar2;
  uint *puVar3;
  uint uVar4;
  int *piVar5;
  int *piVar6;
  int local_3c [4];
  int local_2c;
  int *local_28;
  uint local_24;
  uint local_1c;
  _s_FuncInfo *local_18;
  undefined4 local_14;
  int *local_10;
  int local_c;
  uint local_8;
  
  if (*(int *)param_1 != -0x7ffffffd) {
    iVar1 = ___vcrt_getptd();
    if (*(int *)(iVar1 + 8) != 0) {
      pvVar2 = EncodePointer((PVOID)0x0);
      iVar1 = ___vcrt_getptd();
      if ((((*(PVOID *)(iVar1 + 8) != pvVar2) && (*(int *)param_1 != -0x1fbcb0b3)) &&
          (*(int *)param_1 != -0x1fbcbcae)) &&
         (iVar1 = FUN_10004079((int *)param_1,(undefined4 *)param_2,param_3,param_4,param_5,param_7,
                               param_8), iVar1 != 0)) {
        return;
      }
    }
    local_18 = param_5;
    local_14 = 0;
    if (param_5->nTryBlocks == 0) {
                    /* WARNING: Subroutine does not return */
      _abort();
    }
    FUN_10003faa(&local_28,&local_18,param_6,param_4,(int)param_5,param_7);
    local_10 = local_28;
    if (local_24 < local_1c) {
      local_c = local_24 * 0x14;
      uVar4 = local_24;
      do {
        piVar5 = (int *)(*(int *)(*local_10 + 0x10) + local_c);
        piVar6 = local_3c;
        local_8 = uVar4;
        for (iVar1 = 5; iVar1 != 0; iVar1 = iVar1 + -1) {
          *piVar6 = *piVar5;
          piVar5 = piVar5 + 1;
          piVar6 = piVar6 + 1;
        }
        if ((local_3c[0] <= param_6) && (param_6 <= local_3c[1])) {
          puVar3 = (uint *)(local_2c + -0x10 + local_3c[3] * 0x10);
          if (((puVar3[1] == 0) || (*(char *)(puVar3[1] + 8) == '\0')) && ((*puVar3 & 0x40) == 0)) {
            FUN_10004b75(param_1,param_2,param_3,param_4,param_5,puVar3,(byte *)0x0,local_3c,param_7
                         ,param_8);
            uVar4 = local_8;
          }
        }
        uVar4 = uVar4 + 1;
        local_c = local_c + 0x14;
      } while (uVar4 < local_1c);
    }
  }
  return;
}

