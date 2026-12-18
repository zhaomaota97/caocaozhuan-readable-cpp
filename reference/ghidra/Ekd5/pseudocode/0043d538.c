/* Ghidra pseudocode, not original source. Address: 0043d538 */

undefined4 __fastcall FUN_0043d538(int *param_1)

{
  undefined1 uVar1;
  bool bVar2;
  byte bVar3;
  char cVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  undefined1 *puVar5;
  undefined2 extraout_var_05;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  uint uVar7;
  undefined1 uVar8;
  int iVar9;
  uint local_24;
  uint local_20;
  uint local_1c;
  undefined1 *local_18;
  int local_14;
  undefined1 local_10 [4];
  byte local_c;
  uint local_8;
  
  FUN_0045f710(&local_1c);
  FUN_0045f710(local_10);
  local_8 = CONCAT31(local_8._1_3_,0xff);
  local_20._0_1_ = 0xff;
  uVar1 = FUN_0043f8be(param_1,extraout_EDX);
  local_20 = CONCAT31(local_20._1_3_,uVar1);
  bVar2 = FUN_00406710((int)param_1);
  if ((CONCAT31(extraout_var,bVar2) == 0) && ((DAT_004b4230 & 4) == 0)) {
    local_8 = local_8 & 0xffffff00;
  }
  else {
    bVar2 = FUN_00425af0(param_1,0x80);
    if (((CONCAT31(extraout_var_00,bVar2) == 0) &&
        (cVar4 = FUN_00425ad0((int)param_1), cVar4 == '\a')) || ((DAT_004b4230 & 4) != 0)) {
      bVar3 = FUN_004066e0(param_1,8);
      if (CONCAT31(extraout_var_01,bVar3) == 0) {
        bVar2 = FUN_00425af0(param_1,2);
        if (CONCAT31(extraout_var_02,bVar2) != 0) {
          local_8 = CONCAT31(local_8._1_3_,6);
        }
      }
      else {
        local_8 = CONCAT31(local_8._1_3_,5);
      }
    }
    else {
      local_8 = CONCAT31(local_8._1_3_,1);
    }
  }
  iVar9 = 1;
  uVar8 = 0xff;
  uVar1 = 0xff;
  uVar7 = 0;
  bVar3 = FUN_0043f74f(param_1);
  FUN_00438308(param_1,(byte *)((int)param_1 + 6),CONCAT31(extraout_var_03,bVar3),uVar7,uVar1,uVar8,
               iVar9);
  bVar2 = FUN_0043ff54((int)param_1);
  if ((CONCAT31(extraout_var_04,bVar2) == 0) && (cVar4 = FUN_00425ad0((int)param_1), cVar4 != '\a'))
  {
    FUN_004350f0(&DAT_004b4250,1);
  }
  else {
    FUN_00451c03(&DAT_004b4250,1);
  }
  if ((local_20 & 0xff) != 0xff) {
    FUN_004539dc(&DAT_004b4250,(uint)*(ushort *)((int)param_1 + 6),(undefined1)local_20,0);
  }
  FUN_00453b13(&DAT_004b4250);
  do {
    while( true ) {
      if ((local_8 & 0xff) != 0xff) goto LAB_0043d801;
      puVar5 = (undefined1 *)FUN_0045418f(&DAT_004b4250);
      FUN_004065a0(&local_1c,puVar5);
      if ((local_1c & 0xff) == 0xff) {
        local_8 = CONCAT31(local_8._1_3_,2);
        goto LAB_0043d801;
      }
      iVar9 = FUN_004401a8(param_1,(byte *)&local_1c);
      if ((iVar9 != 0) &&
         (iVar9 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
         *(char *)(iVar9 + 0x12c0 + (local_1c & 0xff) + (local_1c >> 8 & 0xff) * (uint)DAT_004b422c)
         != -1)) {
        local_8 = CONCAT31(local_8._1_3_,4);
        goto LAB_0043d801;
      }
      bVar3 = FUN_00435884((byte *)&local_1c);
      if (bVar3 == *(byte *)(param_1 + 1)) {
        local_8 = CONCAT31(local_8._1_3_,3);
        goto LAB_0043d801;
      }
      if ((DAT_004b4230 & 8) != 0) break;
      FUN_0047467a(&DAT_004b69b0,2,1);
      bVar3 = FUN_00435884((byte *)&local_1c);
      if ((bVar3 == 0xff) ||
         (iVar9 = FUN_0047fa40(&DAT_004aeb38,0,0,4),
         *(char *)(iVar9 + 0x12c0 + (local_1c & 0xff) + (local_1c >> 8 & 0xff) * (uint)DAT_004b422c)
         == -1)) {
        FUN_0042f699(2);
      }
      else {
        FUN_0042f699(2);
      }
    }
    bVar3 = FUN_00435884((byte *)&local_1c);
  } while (bVar3 != 0xff);
  FUN_004350c0(param_1,(undefined1 *)&local_1c,0,0);
  local_8 = CONCAT31(local_8._1_3_,3);
LAB_0043d801:
  switch(local_8 & 0xff) {
  case 0:
    puVar5 = (undefined1 *)FUN_0045418f(&DAT_004b4250);
    FUN_004065a0(&local_1c,puVar5);
    if ((local_1c & 0xff) == 0xff) {
      FUN_0047467a(&DAT_004b69b0,1,1);
    }
    else {
      FUN_0047467a(&DAT_004b69b0,2,1);
      FUN_0042f699(2);
    }
    break;
  case 1:
    puVar5 = (undefined1 *)FUN_0045418f(&DAT_004b4250);
    FUN_004065a0(&local_1c,puVar5);
    if ((local_1c & 0xff) == 0xff) {
      FUN_0047467a(&DAT_004b69b0,1,1);
    }
    else {
      FUN_0047467a(&DAT_004b69b0,2,1);
      FUN_0042f699(2);
    }
    break;
  case 2:
    FUN_0047467a(&DAT_004b69b0,1,1);
    break;
  case 5:
    puVar5 = (undefined1 *)FUN_0045418f(&DAT_004b4250);
    FUN_004065a0(&local_1c,puVar5);
    if ((local_1c & 0xff) == 0xff) {
      FUN_0047467a(&DAT_004b69b0,1,1);
    }
    else {
      FUN_0047467a(&DAT_004b69b0,2,1);
      FUN_0042f699(2);
    }
    break;
  case 6:
    puVar5 = (undefined1 *)FUN_0045418f(&DAT_004b4250);
    FUN_004065a0(&local_1c,puVar5);
    if ((local_1c & 0xff) == 0xff) {
      FUN_0047467a(&DAT_004b69b0,1,1);
    }
    else {
      FUN_0047467a(&DAT_004b69b0,2,1);
      FUN_0042f699(2);
    }
  }
  FUN_00451c03(&DAT_004b4250,0);
  FUN_004350f0(&DAT_004b4250,0);
  FUN_004539dc(&DAT_004b4250,CONCAT22(extraout_var_05,*(undefined2 *)((int)param_1 + 6)),0xff,0);
  FUN_00453b13(&DAT_004b4250);
  if ((local_8 & 0xff) == 3) {
    FUN_0047467a(&DAT_004b69b0,0,1);
    uVar6 = 1;
  }
  else if ((local_8 & 0xff) == 4) {
    local_18 = FUN_00437e2e(param_1,(byte *)((int)param_1 + 6),(undefined1 *)&local_1c,0xff,'\0');
    FUN_0045f710(&local_24);
    FUN_00442ae4((int)param_1);
    local_14 = 0;
    while (iVar9 = FUN_0043b420((char *)((int)param_1 + 6),(char *)&local_1c), iVar9 == 0) {
      local_c = local_18[local_14];
      puVar5 = FUN_004359f5((undefined1 *)((int)param_1 + 6),
                            CONCAT31((int3)((uint)extraout_ECX >> 8),local_c));
      FUN_004065a0(&local_24,puVar5);
      if ((local_24 & 0xff) != 0xff) {
        FUN_0044201b(param_1,local_c);
        FUN_004065a0((void *)((int)param_1 + 6),(undefined1 *)&local_24);
      }
      local_14 = local_14 + 1;
    }
    FUN_00442abb((int)param_1);
    FUN_00442718(param_1,4);
    uVar6 = 1;
  }
  else {
    uVar6 = 0;
  }
  return uVar6;
}

