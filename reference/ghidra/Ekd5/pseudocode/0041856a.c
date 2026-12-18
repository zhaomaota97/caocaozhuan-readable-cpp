/* Ghidra pseudocode, not original source. Address: 0041856a */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

bool FUN_0041856a(void)

{
  byte bVar1;
  bool bVar2;
  ushort uVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined2 extraout_var_01;
  undefined2 extraout_var_02;
  uint uVar4;
  byte bVar5;
  uint local_1c;
  undefined *local_c;
  
  bVar5 = 0;
  while ((bVar5 < 5 && (*(int *)(&DAT_004b0a04 + (uint)bVar5 * 4) != 0))) {
    bVar5 = bVar5 + 1;
  }
  bVar5 = bVar5 == 5;
  if ((bool)bVar5) {
    _DAT_004b5ee0 = &DAT_004a1b68;
  }
  for (bVar1 = 0; bVar1 < 5; bVar1 = bVar1 + 1) {
    if (((*(int *)(&DAT_004b09f0 + (uint)bVar1 * 4) != 0) &&
        (*(int *)(&DAT_004b09f0 + (uint)bVar1 * 4) != 0xffff)) &&
       (bVar2 = FUN_0041a190(*(int *)(&DAT_004b09f0 + (uint)bVar1 * 4)),
       CONCAT31(extraout_var,bVar2) != 0)) {
      *(undefined **)(&DAT_004b5ee0 + (uint)bVar5 * 4) =
           &DAT_004a1b68 + *(int *)(&DAT_004b09f0 + (uint)bVar1 * 4) * 0x48;
      bVar5 = bVar5 + 1;
    }
  }
  *(undefined4 *)(&DAT_004b5ee0 + (uint)bVar5 * 4) = 0;
  if (DAT_004b09ec < bVar5) {
    DAT_004b09ec = bVar5;
  }
  if (DAT_004b09ec == bVar5) {
    local_c = &DAT_004b5ee0;
  }
  else {
    uVar4 = (uint)bVar5;
    for (local_1c = 0; local_1c < 0x200; local_1c = local_1c + 1) {
      bVar2 = FUN_0041a190(local_1c);
      if (CONCAT31(extraout_var_00,bVar2) != 0) {
        bVar1 = 0;
        while ((*(int *)(&DAT_004b5ee0 + (uint)bVar1 * 4) != 0 &&
               (uVar3 = FUN_00409500(*(ushort **)(&DAT_004b5ee0 + (uint)bVar1 * 4)),
               CONCAT22(extraout_var_01,uVar3) != local_1c))) {
          bVar1 = bVar1 + 1;
        }
        if (bVar1 == bVar5) {
          bVar1 = 0;
          while ((bVar1 < 5 && (*(uint *)(&DAT_004b0a04 + (uint)bVar1 * 4) != local_1c))) {
            bVar1 = bVar1 + 1;
          }
          if (bVar1 == 5) {
            *(undefined **)(&DAT_004b5ee0 + (uint)bVar5 * 4) = &DAT_004a1b68 + local_1c * 0x48;
            bVar5 = bVar5 + 1;
          }
        }
      }
      *(undefined4 *)(&DAT_004b5ee0 + (uint)bVar5 * 4) = 0;
    }
    local_c = FUN_0045e6b3((int *)&DAT_004b5ee0,uVar4,(uint)DAT_004b09ec);
  }
  bVar5 = 0;
  while (*(int *)(local_c + (uint)bVar5 * 4) != 0) {
    uVar3 = FUN_00409500(*(ushort **)(local_c + (uint)bVar5 * 4));
    *(uint *)(&DAT_0048b350 + (uint)bVar5 * 4) = CONCAT22(extraout_var_02,uVar3);
    bVar5 = bVar5 + 1;
  }
  *(undefined4 *)(&DAT_0048b350 + (uint)bVar5 * 4) = 0xffff;
  return bVar5 != 0;
}

