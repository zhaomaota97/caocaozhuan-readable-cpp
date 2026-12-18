/* Ghidra pseudocode, not original source. Address: 0047d723 */

void __cdecl FUN_0047d723(uint param_1)

{
  undefined1 uVar1;
  int iVar2;
  undefined1 uVar3;
  
  if ((&DAT_004ba3e0)[DAT_004bd044] == 5) {
    uVar3 = (undefined1)(&DAT_004b93b8)[DAT_004bd044];
    uVar1 = (undefined1)(&DAT_004b9c70)[DAT_004bd044];
  }
  else {
    uVar3 = (undefined1)(&DAT_004b9c70)[DAT_004bd044];
    if ((&DAT_004ba3e0)[DAT_004bd044] == 4) {
      uVar1 = 0;
    }
    else {
      uVar1 = (undefined1)(&DAT_004b93b8)[DAT_004bd044];
    }
  }
  iVar2 = 0;
  do {
    if ((param_1 & 0x8000) == 0) {
      (&DAT_004b78e8)[iVar2] = uVar1;
    }
    else {
      (&DAT_004b78e8)[iVar2] = uVar3;
    }
    param_1 = param_1 << 1;
    iVar2 = iVar2 + 1;
  } while (iVar2 < 0x10);
  return;
}

