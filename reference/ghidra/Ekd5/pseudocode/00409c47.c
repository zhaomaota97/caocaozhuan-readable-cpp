/* Ghidra pseudocode, not original source. Address: 00409c47 */

int __fastcall FUN_00409c47(int *param_1)

{
  int iVar1;
  int iVar2;
  
  if (*param_1 == 0) {
    iVar1 = 0;
  }
  else {
    iVar1 = *param_1;
    if (*(int *)(iVar1 + 0x14) == 0) {
      iVar2 = *(int *)(iVar1 + 4) * (uint)*(ushort *)(iVar1 + 0xe) + 0x1f;
      iVar2 = ((int)(iVar2 + (iVar2 >> 0x1f & 0x1fU)) >> 5) * 0x20;
      iVar1 = ((int)(iVar2 + (iVar2 >> 0x1f & 7U)) >> 3) * *(int *)(iVar1 + 8);
    }
    else {
      iVar1 = *(int *)(iVar1 + 0x14);
    }
  }
  return iVar1;
}

