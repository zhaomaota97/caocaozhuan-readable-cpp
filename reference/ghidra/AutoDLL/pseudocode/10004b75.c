/* Ghidra pseudocode, not original source. Address: 10004b75 */


void __cdecl
FUN_10004b75(EHExceptionRecord *param_1,EHRegistrationNode *param_2,undefined4 param_3,void *param_4
            ,_s_FuncInfo *param_5,uint *param_6,byte *param_7,int *param_8,int param_9,
            EHRegistrationNode *param_10)

{
  EHRegistrationNode *pEVar1;
  void *pvVar2;
  
  if (param_7 != (byte *)0x0) {
    FUN_10004ad9((int)param_1,(uint *)param_2,param_6,param_7);
  }
  pEVar1 = param_2;
  if (param_10 != (EHRegistrationNode *)0x0) {
    pEVar1 = param_10;
  }
  _UnwindNestedFrames(pEVar1,param_1);
  FUN_10005533(param_2,param_4,param_5,*param_8);
  FUN_10005b9d((int)param_2,param_5,param_8[1] + 1);
  pvVar2 = (void *)FUN_100052c0((int)param_1,(int)param_2,param_3,param_5,param_6[3],param_9,0x100);
  if (pvVar2 != (void *)0x0) {
    _JumpToContinuation(pvVar2,param_2);
  }
  return;
}

