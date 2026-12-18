/* Ghidra pseudocode, not original source. Address: 0047d689 */

undefined4 __cdecl FUN_0047d689(int *param_1,int *param_2,int *param_3)

{
  int *piVar1;
  int *piVar2;
  int iVar3;
  undefined4 uVar4;
  int iVar5;
  int iVar6;
  
  piVar2 = param_2;
  piVar1 = param_2 + 1;
  param_2 = (int *)*piVar1;
  if (*piVar1 <= param_3[1]) {
    param_2 = (int *)param_3[1];
  }
  param_1[1] = (int)param_2;
  iVar3 = *param_3;
  if (*param_3 < *piVar2) {
    iVar3 = *piVar2;
  }
  *param_1 = iVar3;
  iVar5 = piVar2[2];
  if (param_3[2] <= piVar2[2]) {
    iVar5 = param_3[2];
  }
  param_1[2] = iVar5;
  iVar6 = param_3[3];
  if (piVar2[3] < param_3[3]) {
    iVar6 = piVar2[3];
  }
  param_1[3] = iVar6;
  iVar5 = (iVar3 + iVar5) / 2;
  iVar3 = ((int)param_2 + iVar6) / 2;
  if (((((iVar5 < *piVar2) || (piVar2[2] < iVar5)) || (iVar3 < piVar2[1])) ||
      ((piVar2[3] < iVar3 || (iVar5 < *param_3)))) ||
     ((param_3[2] < iVar5 || ((iVar3 < param_3[1] || (param_3[3] < iVar3)))))) {
    uVar4 = 0;
  }
  else {
    uVar4 = 1;
  }
  return uVar4;
}

