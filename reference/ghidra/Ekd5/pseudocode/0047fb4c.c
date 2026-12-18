/* Ghidra pseudocode, not original source. Address: 0047fb4c */

int __cdecl FUN_0047fb4c(byte *param_1)

{
  byte bVar1;
  bool bVar2;
  int iVar3;
  uint uVar4;
  int iVar5;
  int iVar6;
  
  bVar1 = *param_1;
  bVar2 = false;
  iVar6 = 10;
  if (bVar1 != 0x2b) {
    if (bVar1 == 0x2d) {
      bVar2 = true;
    }
    else {
      if (bVar1 != 0x30) goto LAB_0047fb77;
      iVar6 = 8;
      param_1 = param_1 + 1;
      if ((*param_1 != 0x78) && (*param_1 != 0x58)) goto LAB_0047fb77;
      iVar6 = 0x10;
    }
  }
  param_1 = param_1 + 1;
LAB_0047fb77:
  iVar3 = 0;
  bVar1 = *param_1;
  while (bVar1 != 0) {
    uVar4 = (uint)*param_1;
    iVar5 = uVar4 - 0x30;
    if ((9 < iVar5) && (iVar5 = uVar4 - 0x37, 0xf < iVar5)) {
      iVar5 = uVar4 - 0x57;
    }
    param_1 = param_1 + 1;
    iVar3 = iVar6 * iVar3 + iVar5;
    bVar1 = *param_1;
  }
  if (bVar2) {
    iVar3 = -iVar3;
  }
  return iVar3;
}

