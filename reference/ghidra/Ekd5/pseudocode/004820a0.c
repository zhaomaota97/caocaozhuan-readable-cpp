/* Ghidra pseudocode, not original source. Address: 004820a0 */

void __cdecl
FUN_004820a0(PEXCEPTION_RECORD param_1,PVOID param_2,undefined4 param_3,undefined4 param_4,
            int param_5,int param_6,PVOID param_7,PVOID param_8)

{
  PVOID pvVar1;
  PVOID pvVar2;
  int iVar3;
  int *piVar4;
  int iVar5;
  
  pvVar2 = param_8;
  pvVar1 = param_7;
  if ((DAT_004bccac != 0) &&
     (iVar3 = FUN_00480d10(&param_1->ExceptionCode,param_2,param_3,param_4,param_5,param_7,param_8),
     iVar3 != 0)) {
    return;
  }
  piVar4 = (int *)FUN_00480e70(param_5,(int)pvVar1,param_6,(uint *)&param_8,(uint *)&param_7);
  if (param_8 < param_7) {
    do {
      if ((*piVar4 <= param_6) && (param_6 <= piVar4[1])) {
        iVar5 = piVar4[4] + piVar4[3] * 0x10;
        iVar3 = *(int *)(iVar5 + -0xc);
        if ((iVar3 == 0) || (*(char *)(iVar3 + 8) == '\0')) {
          FUN_00482250(param_1,param_2,param_3,param_4,param_5,(byte *)(iVar5 + -0x10),(byte *)0x0,
                       piVar4,(int)pvVar1,pvVar2);
        }
      }
      param_8 = (PVOID)((int)param_8 + 1);
      piVar4 = piVar4 + 5;
    } while (param_8 < param_7);
  }
  return;
}

