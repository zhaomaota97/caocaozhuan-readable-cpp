/* Ghidra pseudocode, not original source. Address: 0047c883 */

void __cdecl FUN_0047c883(int param_1,int param_2,int param_3,int param_4)

{
  int iVar1;
  int iVar2;
  int iVar3;
  
  iVar2 = DAT_004bd044;
  if ((param_3 != 0) && (param_4 != 0)) {
    if (DAT_004bc018 == 0) {
      FUN_0047c966(DAT_004bd044,param_1,param_2,param_3,param_4);
    }
    else {
      iVar3 = DAT_004bd044 * 4;
      if ((&DAT_004b7a90)[DAT_004bd044] == 0) {
        (&DAT_004b7a90)[DAT_004bd044] = param_3;
        *(int *)(&DAT_004b7dc8 + iVar3) = param_1;
      }
      else {
        iVar1 = *(int *)(&DAT_004b7dc8 + iVar3);
        if ((&DAT_004b7a90)[DAT_004bd044] + iVar1 < param_3 + param_1) {
          (&DAT_004b7a90)[DAT_004bd044] = (param_3 + param_1) - iVar1;
        }
        if (param_1 < iVar1) {
          *(int *)(&DAT_004b7dc8 + iVar3) = param_1;
          (&DAT_004b7a90)[iVar2] = (&DAT_004b7a90)[iVar2] + (iVar1 - param_1);
        }
      }
      if ((&DAT_004b7c20)[iVar2] == 0) {
        (&DAT_004b7c20)[iVar2] = param_4;
        *(int *)(&DAT_004b7f58 + iVar3) = param_2;
      }
      else {
        iVar1 = *(int *)(&DAT_004b7f58 + iVar3);
        if (iVar1 + (&DAT_004b7c20)[iVar2] < param_4 + param_2) {
          (&DAT_004b7c20)[iVar2] = (param_4 + param_2) - iVar1;
        }
        if (param_2 < iVar1) {
          *(int *)(&DAT_004b7f58 + iVar3) = param_2;
          (&DAT_004b7c20)[iVar2] = (&DAT_004b7c20)[iVar2] + (iVar1 - param_2);
        }
      }
    }
  }
  return;
}

