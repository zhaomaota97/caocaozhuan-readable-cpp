/* Ghidra pseudocode, not original source. Address: 10004ad9 */


/* WARNING: Function: __SEH_prolog4 replaced with injection: SEH_prolog4 */

void __cdecl FUN_10004ad9(int param_1,uint *param_2,uint *param_3,byte *param_4)

{
  char cVar1;
  undefined3 extraout_var;
  int iVar2;
  uint *puVar3;
  void *local_14;
  
  puVar3 = param_2;
  if (-1 < (int)*param_3) {
    puVar3 = (uint *)((int)param_2 + param_3[2] + 0xc);
  }
  cVar1 = FUN_1000499b(param_1,param_2,param_3,param_4);
  if (CONCAT31(extraout_var,cVar1) == 1) {
    iVar2 = ___AdjustPointer(*(int *)(param_1 + 0x18),(int *)(param_4 + 8));
    FUN_100056bb(puVar3,*(undefined **)(param_4 + 0x18),iVar2);
  }
  else if (CONCAT31(extraout_var,cVar1) == 2) {
    iVar2 = ___AdjustPointer(*(int *)(param_1 + 0x18),(int *)(param_4 + 8));
    FUN_100056cb(puVar3,*(undefined **)(param_4 + 0x18),iVar2,1);
  }
  ExceptionList = local_14;
  return;
}

