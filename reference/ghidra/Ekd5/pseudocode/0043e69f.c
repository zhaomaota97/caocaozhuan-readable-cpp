/* Ghidra pseudocode, not original source. Address: 0043e69f */

void __cdecl FUN_0043e69f(byte param_1,undefined1 param_2,byte param_3)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined2 *puVar5;
  undefined2 extraout_var_00;
  int iVar6;
  undefined3 extraout_var;
  uint uVar7;
  undefined4 extraout_EDX;
  undefined4 uVar8;
  byte local_8;
  byte bStack_7;
  
  puVar5 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  uVar1 = *puVar5;
  bStack_7 = (byte)((ushort)uVar1 >> 8);
  local_8 = (byte)uVar1;
  FUN_0045503f(&DAT_004b4250,local_8,bStack_7);
  FUN_0044fa7e(CONCAT22(extraout_var_00,uVar1));
  switch(param_2) {
  case 0:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = '\'';
    }
    else if (bVar3 < param_3) {
      cVar2 = '\"';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 1:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = '(';
    }
    else if (bVar3 < param_3) {
      cVar2 = '#';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 2:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_0041dfd0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = '\'';
    }
    else if (bVar3 < param_3) {
      cVar2 = '\"';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 3:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_0041dff0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = ')';
    }
    else if (bVar3 < param_3) {
      cVar2 = '$';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 4:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_0041e010((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = '*';
    }
    else if (bVar3 < param_3) {
      cVar2 = '%';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 5:
    if (param_1 == 0xff) {
      bVar3 = 0;
    }
    else {
      bVar3 = FUN_00425b30((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
    }
    if (param_3 < bVar3) {
      cVar2 = '/';
    }
    else if (bVar3 < param_3) {
      cVar2 = '.';
    }
    else {
      cVar2 = -1;
    }
    break;
  case 6:
    if ((param_3 & 0x80) == 0) {
      cVar2 = -1;
      if ((param_3 & 2) != 0) {
        cVar2 = '2';
      }
      if ((param_3 & 4) != 0) {
        cVar2 = '3';
      }
      if ((param_3 & 8) != 0) {
        cVar2 = '0';
      }
      if ((param_3 & 0x10) != 0) {
        cVar2 = '1';
      }
    }
    else {
      cVar2 = ',';
    }
    break;
  default:
    cVar2 = -1;
  }
  if (cVar2 != -1) {
    uVar8 = 0x44c00;
    iVar6 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
    FUN_004014f8(&DAT_004917b0,(uint *)s_MEFF_E5_0048bbf8,
                 CONCAT31((int3)((uint)extraout_EDX >> 8),cVar2),iVar6,uVar8);
    uVar4 = FUN_00401e3c(&DAT_004917b0);
    if (CONCAT31(extraout_var,uVar4) != 0) {
      FUN_00401e5c(&DAT_004917b0,(void *)0x0);
    }
    FUN_004016ab(&DAT_004917b0);
  }
  uVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  FUN_00479a01(uVar7);
  return;
}

