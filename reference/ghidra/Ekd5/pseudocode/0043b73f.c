/* Ghidra pseudocode, not original source. Address: 0043b73f */

uint __thiscall FUN_0043b73f(void *this,int param_1,int param_2,byte param_3)

{
  byte bVar1;
  char cVar2;
  undefined2 uVar3;
  int *piVar4;
  int iVar5;
  int iVar6;
  undefined *puVar7;
  undefined3 extraout_var;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  int *this_00;
  uint extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 uVar11;
  undefined4 extraout_EDX_04;
  uint local_3c;
  byte local_32;
  uint local_14;
  
  if (param_1 == 0) {
    bVar1 = *(byte *)((int)this + 4);
    local_32 = FUN_0041c2b0(param_2);
  }
  else {
    bVar1 = FUN_0041c2b0(param_2);
    local_32 = *(byte *)((int)this + 4);
  }
  piVar4 = (int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24);
  this_00 = (int *)(&DAT_004b2c50 + (uint)local_32 * 0x24);
  iVar5 = FUN_0045f670(piVar4);
  iVar6 = FUN_0045f670(this_00);
  puVar7 = &DAT_004a1b68 + iVar6 * 0x48;
  FUN_0043e320((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
  iVar6 = FUN_00420422(param_3,bVar1,local_32,0);
  if (iVar6 == 0) {
    return 0;
  }
  bVar1 = FUN_004066e0(this_00,8);
  if (((CONCAT31(extraout_var,bVar1) != 0) && (param_3 != 9)) && (param_3 != 0x15)) {
    return 100;
  }
  uVar8 = FUN_0043f5e3(piVar4);
  uVar9 = FUN_0043f67f(piVar4);
  uVar8 = uVar8 + uVar9;
  uVar9 = FUN_0043f5e3(this_00);
  uVar10 = FUN_0043f67f(this_00);
  uVar9 = uVar9 + uVar10;
  if (uVar8 < uVar9 * 2) {
    if (uVar8 < uVar9) {
      if (uVar8 < uVar9 >> 1) {
        iVar6 = FUN_0047fa9e(uVar8,uVar9 / 3);
        uVar8 = (uint)((ulonglong)(uint)(iVar6 * 0x1e) % ((ulonglong)uVar9 / 3));
        local_14 = (int)((ulonglong)(uint)(iVar6 * 0x1e) / ((ulonglong)uVar9 / 3)) + 0x1e;
      }
      else {
        iVar6 = FUN_0047fa9e(uVar8,uVar9 >> 1);
        uVar8 = (uint)(iVar6 * 0x1e) % (uVar9 >> 1);
        local_14 = (uint)(iVar6 * 0x1e) / (uVar9 >> 1) + 0x3c;
      }
    }
    else {
      iVar6 = FUN_0047fa9e(uVar8,uVar9);
      uVar8 = (uint)(iVar6 * 10) % uVar9;
      local_14 = (uint)(iVar6 * 10) / uVar9 + 0x5a;
    }
  }
  else {
    local_14 = 100;
    uVar8 = extraout_EDX;
  }
  iVar6 = FUN_00407a09(&DAT_004a1b68 + iVar5 * 0x48,uVar8,'4');
  uVar11 = extraout_EDX_00;
  if (iVar6 != 0) {
    iVar6 = 100;
    bVar1 = FUN_00407af2(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX_00,'4');
    local_14 = FUN_0047fa89(local_14,(uint)bVar1,iVar6);
    uVar11 = extraout_EDX_01;
  }
  iVar5 = FUN_00407a09(puVar7,uVar11,'6');
  uVar11 = extraout_EDX_02;
  if (iVar5 != 0) {
    bVar1 = FUN_00407af2(puVar7,extraout_EDX_02,'6');
    local_14 = FUN_0047fa9e(local_14,(uint)bVar1);
    uVar11 = extraout_EDX_03;
  }
  iVar5 = FUN_00407a09(puVar7,uVar11,'7');
  if (iVar5 != 0) {
    bVar1 = FUN_00407af2(puVar7,extraout_EDX_04,'7');
    local_14 = FUN_0047fa9e(local_14,(uint)bVar1);
  }
  switch(param_3) {
  case 0:
    break;
  case 1:
  case 2:
  case 6:
  case 7:
  case 0xb:
  case 0xd:
  case 0xe:
  case 0x10:
  case 0x16:
  case 0x17:
  case 0x19:
  case 0x21:
  case 0x32:
  case 0x34:
    local_14 = (local_14 * 9) / 10;
    break;
  case 3:
  case 8:
  case 0x12:
  case 0x18:
  case 0x1a:
  case 0x1b:
  case 0x1d:
  case 0x1f:
  case 0x22:
  case 0x23:
  case 0x25:
  case 0x36:
  case 0x38:
    local_14 = (local_14 << 2) / 5;
    break;
  case 4:
  case 0x14:
  case 0x1c:
  case 0x1e:
  case 0x24:
    local_14 = (local_14 * 3) / 5;
    break;
  case 9:
    cVar2 = FUN_0041c2b0((int)this_00);
    if (cVar2 != '\0') {
      iVar5 = FUN_0045f670(this_00);
      uVar3 = FUN_00406630(0x492f90);
      if (iVar5 != CONCAT22(extraout_var_00,uVar3)) {
        local_14 = local_14 / 3;
        break;
      }
    }
    local_14 = 0;
    break;
  case 0x15:
    cVar2 = FUN_0041c2b0((int)this_00);
    if (cVar2 != '\0') {
      iVar5 = FUN_0045f670(this_00);
      uVar3 = FUN_00406630(0x492f90);
      if (iVar5 != CONCAT22(extraout_var_01,uVar3)) {
        local_14 = local_14 >> 1;
        break;
      }
    }
    local_14 = 0;
    break;
  case 0x20:
    local_14 = local_14 >> 1;
    break;
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
  case 0x2c:
  case 0x2d:
  case 0x30:
  case 0x35:
  case 0x37:
  case 0x39:
  case 0x43:
    local_14 = 100;
    break;
  case 0x2e:
    if ((param_1 == 0) || (cVar2 = FUN_0041e030((int)this_00), cVar2 != '\0')) {
      local_14 = 100;
    }
    else {
      local_14 = 0;
    }
    break;
  case 0x2f:
    if ((param_1 == 0) || (cVar2 = FUN_0041e030((int)this_00), cVar2 != '\0')) {
      local_14 = (local_14 * 9) / 10;
    }
    else {
      local_14 = 0;
    }
  }
  if ((param_3 == 0x14) && (cVar2 = FUN_0043b470(piVar4), cVar2 == '\f')) {
    local_14 = local_14 * 3 >> 1;
  }
  local_3c = local_14;
  if (100 < local_14) {
    local_3c = 100;
  }
  return local_3c;
}

