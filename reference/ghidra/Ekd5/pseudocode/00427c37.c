/* Ghidra pseudocode, not original source. Address: 00427c37 */

/* WARNING: Removing unreachable block (ram,0x00427cad) */

void FUN_00427c37(void)

{
  void *this;
  int iVar1;
  bool bVar2;
  ushort uVar3;
  short sVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  int local_10;
  
  for (uVar3 = 0; uVar3 < DAT_00498074; uVar3 = uVar3 + 1) {
    this = (void *)(&DAT_0049efc0)[uVar3];
    sVar4 = FUN_0042adf0((int)this);
    FUN_0042ad50(this,sVar4 + 0x10);
  }
  for (uVar3 = 0; uVar3 < DAT_00498074; uVar3 = uVar3 + 1) {
    local_10 = (&DAT_0049efc0)[uVar3];
    uVar5 = FUN_0042add0(local_10);
    uVar6 = FUN_0042aa20(local_10);
    uVar5 = *(ushort *)(&DAT_00498080 + ((uint)uVar5 * 100 + (uint)uVar6) * 2);
    uVar6 = uVar3;
    while (uVar6 = uVar6 + 1, uVar6 < DAT_00498074) {
      iVar1 = (&DAT_0049efc0)[uVar6];
      uVar7 = FUN_0042add0(iVar1);
      uVar8 = FUN_0042aa20(iVar1);
      uVar7 = *(ushort *)(&DAT_00498080 + ((uint)uVar7 * 100 + (uint)uVar8) * 2);
      bVar2 = false;
      if (uVar7 < uVar5) {
        bVar2 = true;
      }
      else if (uVar5 == uVar7) {
        uVar8 = FUN_0042ad70(local_10);
        uVar9 = FUN_0042ad70(iVar1);
        if (uVar9 < uVar8) {
          bVar2 = true;
        }
      }
      if (bVar2) {
        (&DAT_0049efc0)[uVar3] = iVar1;
        (&DAT_0049efc0)[uVar6] = local_10;
        local_10 = iVar1;
        uVar5 = uVar7;
      }
    }
  }
  return;
}

