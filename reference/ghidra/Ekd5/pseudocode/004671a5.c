/* Ghidra pseudocode, not original source. Address: 004671a5 */

int FUN_004671a5(byte *param_1,byte *param_2,undefined4 param_3)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar4;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined3 extraout_var_04;
  int iVar5;
  int iVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  uint local_8;
  
  local_8 = 0;
  switch(param_3) {
  case 0:
    local_8 = (uint)*param_1 - (uint)*param_2;
    break;
  case 1:
    uVar4 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    if ((uVar4 & 0xff) < 2) {
      local_8 = (uint)param_2[2];
    }
    else {
      local_8 = 0xffffffff;
    }
    uVar4 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    if ((uVar4 & 0xff) < 2) {
      local_8 = local_8 - param_1[2];
    }
    else {
      local_8 = local_8 + 1;
    }
    break;
  case 2:
    uVar4 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    if ((uVar4 & 0xff) < 2) {
      local_8 = (uint)param_2[3];
    }
    else {
      local_8 = 0xffffffff;
    }
    uVar4 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    if ((uVar4 & 0xff) < 2) {
      local_8 = local_8 - param_1[3];
    }
    else {
      local_8 = local_8 + 1;
    }
    break;
  case 3:
  case 4:
    bVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    bVar3 = FUN_00409540((int)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    local_8 = (uint)bVar2 - (uint)bVar3;
    break;
  case 5:
    bVar1 = FUN_0040c74c((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    if (CONCAT31(extraout_var,bVar1) == 0) {
      local_8 = FUN_004621bb((uint)*param_2,(char *)0x0);
    }
    else {
      bVar2 = FUN_0040c674(&DAT_004a1140 + (uint)*param_2 * 0x19,
                           CONCAT31((int3)((uint)extraout_EDX >> 8),param_2[2]));
      local_8 = (uint)bVar2;
    }
    bVar1 = FUN_0040c74c((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    if (CONCAT31(extraout_var_00,bVar1) == 0) {
      uVar4 = FUN_004621bb((uint)*param_1,(char *)0x0);
    }
    else {
      bVar2 = FUN_0040c674(&DAT_004a1140 + (uint)*param_1 * 0x19,
                           CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[2]));
      uVar4 = (uint)bVar2;
    }
    local_8 = local_8 - uVar4;
    break;
  case 6:
    iVar5 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    iVar6 = FUN_0040e070((int)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    local_8 = iVar5 - iVar6;
    break;
  case 7:
    bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    if (CONCAT31(extraout_var_03,bVar1) == 0) {
      bVar2 = FUN_0040db3e(&DAT_004b0770,*param_2);
      local_8 = (uint)bVar2;
    }
    else {
      bVar2 = FUN_0040d73b(&DAT_004b0770,*param_2);
      bVar3 = FUN_00467676((uint)*param_2);
      local_8 = (uint)bVar2 + (uint)bVar3;
    }
    bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    if (CONCAT31(extraout_var_04,bVar1) == 0) {
      bVar2 = FUN_0040db3e(&DAT_004b0770,*param_1);
      uVar4 = (uint)bVar2;
    }
    else {
      bVar2 = FUN_0040d73b(&DAT_004b0770,*param_1);
      bVar3 = FUN_00467676((uint)*param_1);
      uVar4 = (uint)bVar2 + (uint)bVar3;
    }
    local_8 = local_8 - uVar4;
    break;
  case 8:
    local_8 = *(int *)(param_2 + 4) - *(int *)(param_1 + 4);
    break;
  case 9:
    local_8 = FUN_0040c7a9(&DAT_004a1140 + (uint)*param_1 * 0x19,
                           CONCAT31((int3)((uint)param_2 >> 8),param_1[2]));
    uVar4 = FUN_0040c7a9(&DAT_004a1140 + (uint)*param_2 * 0x19,
                         CONCAT31((int3)((uint)extraout_EDX_00 >> 8),param_2[2]));
    local_8 = local_8 - uVar4;
    break;
  case 10:
    iVar5 = FUN_0040c76e((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    iVar6 = FUN_0040c76e((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    local_8 = iVar5 - iVar6;
    break;
  case 0xb:
    bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*param_2 * 0x19));
    if (CONCAT31(extraout_var_01,bVar1) == 0) {
      bVar2 = FUN_0040db3e(&DAT_004b0770,*param_2);
    }
    else {
      bVar2 = FUN_0040d73b(&DAT_004b0770,*param_2);
    }
    local_8 = (uint)bVar2;
    bVar1 = FUN_0040c72a((uint)(&DAT_004a1140 + (uint)*param_1 * 0x19));
    if (CONCAT31(extraout_var_02,bVar1) == 0) {
      bVar2 = FUN_0040db3e(&DAT_004b0770,*param_1);
    }
    else {
      bVar2 = FUN_0040d73b(&DAT_004b0770,*param_1);
    }
    local_8 = local_8 - bVar2;
    break;
  case 0xc:
    local_8 = *(int *)(param_1 + 8) - *(int *)(param_2 + 8);
  }
  return local_8;
}

