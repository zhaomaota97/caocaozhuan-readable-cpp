/* Ghidra pseudocode, not original source. Address: 0047d1f1 */

void __cdecl FUN_0047d1f1(undefined4 param_1,uint param_2,uint param_3)

{
  int *piVar1;
  int iVar2;
  
  iVar2 = DAT_004bd044;
  piVar1 = &DAT_004b88b8 + DAT_004bd044;
  (&DAT_004ba3e0)[DAT_004bd044] = param_1;
  if (*piVar1 < 4) {
    (&DAT_004b9c70)[iVar2] = (param_2 & 0xf) + 0x10;
    param_3 = (param_3 & 0xf) + 0x10;
  }
  else {
    (&DAT_004b9c70)[iVar2] = param_2;
  }
  (&DAT_004b93b8)[iVar2] = param_3;
  return;
}

