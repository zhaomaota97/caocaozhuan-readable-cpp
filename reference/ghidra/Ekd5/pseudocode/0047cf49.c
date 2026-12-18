/* Ghidra pseudocode, not original source. Address: 0047cf49 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0047cf49(void)

{
  int iVar1;
  int iVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined4 *puVar6;
  int iVar7;
  undefined4 *local_1c;
  int *local_18;
  int local_14;
  int *local_10;
  undefined4 *local_c;
  int local_8;
  
  uVar4 = DAT_004bc028;
  local_14 = 0;
  if (0 < (int)DAT_004bc028) {
    puVar6 = &DAT_004b8278;
    for (uVar5 = DAT_004bc028 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0xf;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004b8408;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0x10;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004b80e8;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0x1f;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004b93b8;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0x10;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004b9c70;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0x1f;
      puVar6 = puVar6 + 1;
    }
    local_1c = &DAT_004b859c;
    puVar6 = &DAT_004b75c0;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004ba3e0;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    puVar6 = &DAT_004ba228;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 4;
      puVar6 = puVar6 + 1;
    }
    local_10 = &DAT_004b9ae0;
    puVar6 = &DAT_004b88b8;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 3;
      puVar6 = puVar6 + 1;
    }
    local_18 = &DAT_004bd128;
    puVar6 = &DAT_004b7a90;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    local_8 = 0;
    local_c = &DAT_004bd120;
    puVar6 = &DAT_004b7c20;
    for (uVar5 = uVar4 & 0x3fffffff; uVar5 != 0; uVar5 = uVar5 - 1) {
      *puVar6 = 0;
      puVar6 = puVar6 + 1;
    }
    do {
      iVar2 = (&DAT_004b9220)[local_14];
      iVar3 = *local_10;
      *(undefined4 *)(&DAT_004b8be4 + local_8) = 0;
      *(undefined4 *)(&DAT_004b8be0 + local_8) = 0;
      iVar1 = iVar3 + -1;
      iVar7 = iVar2 + -1;
      *(int *)(&DAT_004b8bec + local_8) = iVar1;
      *(int *)(&DAT_004b8be8 + local_8) = iVar7;
      *(undefined4 *)(&DAT_004bd124 + local_8) = 0;
      *local_c = 0;
      local_18[1] = iVar1;
      *local_18 = iVar7;
      local_18 = local_18 + 4;
      *(int *)(&DAT_004b7f58 + local_14 * 4) = iVar3;
      *(int *)(&DAT_004b7dc8 + local_14 * 4) = iVar2;
      local_1c[-1] = 0;
      *local_1c = 0;
      local_14 = local_14 + 1;
      local_1c = local_1c + 2;
      local_10 = local_10 + 1;
      local_c = local_c + 4;
      local_8 = local_8 + 0x10;
    } while (local_14 < (int)uVar4);
  }
  iVar1 = DAT_004bd044;
  iVar7 = 0;
  _DAT_004ba3b8 = 0;
  _DAT_004ba210 = 0;
  DAT_004bc01c = 0;
  DAT_004bc020 = 0;
  DAT_004bc024 = 0;
  if (0 < (int)uVar4) {
    do {
      FUN_0047cae3(iVar7);
      FUN_0047d340();
      iVar7 = iVar7 + 1;
    } while (iVar7 < (int)DAT_004bc028);
  }
  FUN_0047cae3(iVar1);
  ShowWindow(DAT_004bbe80,5);
  return;
}

