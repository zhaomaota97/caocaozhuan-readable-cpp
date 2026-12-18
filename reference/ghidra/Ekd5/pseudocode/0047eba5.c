/* Ghidra pseudocode, not original source. Address: 0047eba5 */

bool __cdecl FUN_0047eba5(int param_1)

{
  undefined4 uVar1;
  int iVar2;
  int iVar3;
  
  if (param_1 == 1) {
    if ((0 < DAT_004bc018) && (DAT_004bc018 = DAT_004bc018 + -1, DAT_004bc018 == 0)) {
      FUN_0047c966(DAT_004bd044,*(int *)(&DAT_004b7dc8 + DAT_004bd044 * 4),
                   *(int *)(&DAT_004b7f58 + DAT_004bd044 * 4),(&DAT_004b7a90)[DAT_004bd044],
                   (&DAT_004b7c20)[DAT_004bd044]);
      iVar2 = DAT_004bd044;
      iVar3 = DAT_004bd044 * 4;
      uVar1 = (&DAT_004b9220)[DAT_004bd044];
      (&DAT_004b7c20)[DAT_004bd044] = 0;
      (&DAT_004b7a90)[iVar2] = 0;
      *(undefined4 *)(&DAT_004b7dc8 + iVar3) = uVar1;
      *(undefined4 *)(&DAT_004b7f58 + iVar3) = (&DAT_004b9ae0)[iVar2];
    }
  }
  else {
    DAT_004bc018 = DAT_004bc018 + 1;
  }
  return 0 < DAT_004bc018;
}

