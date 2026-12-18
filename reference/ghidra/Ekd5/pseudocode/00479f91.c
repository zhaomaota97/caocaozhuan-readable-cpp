/* Ghidra pseudocode, not original source. Address: 00479f91 */

int FUN_00479f91(ushort *param_1,ushort *param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  ushort uVar4;
  undefined2 extraout_var;
  undefined2 extraout_var_00;
  int iVar5;
  uint uVar6;
  uint uVar7;
  undefined8 uVar8;
  int local_8;
  
  bVar1 = FUN_00477adc(param_1);
  bVar2 = FUN_00477adc(param_2);
  switch(param_3) {
  case 0:
    uVar3 = FUN_00409500(param_1);
    uVar4 = FUN_00409500(param_2);
    local_8 = CONCAT22(extraout_var,uVar3) - CONCAT22(extraout_var_00,uVar4);
    break;
  case 1:
    uVar6 = FUN_00407872((int)param_2);
    uVar7 = FUN_00407872((int)param_1);
    local_8 = (uVar6 & 0xff) - (uVar7 & 0xff);
    break;
  case 2:
    bVar1 = FUN_004065d0((int)param_2);
    bVar2 = FUN_004065d0((int)param_1);
    local_8 = (uint)bVar1 - (uint)bVar2;
    break;
  case 3:
    bVar1 = FUN_00406650((int)param_2);
    bVar2 = FUN_00406650((int)param_1);
    local_8 = (uint)bVar1 - (uint)bVar2;
    break;
  case 4:
    if ((bVar1 == 0xff) || (param_3 = (uint)bVar2, param_3 == 0xff)) {
      uVar8 = FUN_0040721b(param_2,param_3);
      local_8 = FUN_0040721b(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      local_8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = local_8 - iVar5;
    }
    break;
  case 5:
    if ((bVar1 == 0xff) || (bVar2 == 0xff)) {
      uVar8 = FUN_0040724a(param_2,param_3);
      local_8 = FUN_0040724a(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      local_8 = FUN_00472840((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      iVar5 = FUN_00472840((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = local_8 - iVar5;
    }
    break;
  case 6:
    if ((bVar1 == 0xff) || (bVar2 == 0xff)) {
      uVar8 = FUN_00407126(param_2,(uint)bVar1);
      local_8 = FUN_00407126(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      uVar6 = FUN_0043f4fe((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar7 = FUN_0043f4fe((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = uVar6 - uVar7;
    }
    break;
  case 7:
    if ((bVar1 == 0xff) || (bVar2 == 0xff)) {
      uVar8 = FUN_00407188(param_2,param_3);
      local_8 = FUN_00407188(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      uVar6 = FUN_0043f5e3((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar7 = FUN_0043f5e3((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = uVar6 - uVar7;
    }
    break;
  case 8:
    if ((bVar1 == 0xff) || (param_3 = (uint)bVar2, param_3 == 0xff)) {
      uVar8 = FUN_00407157(param_2,param_3);
      local_8 = FUN_00407157(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      uVar6 = FUN_0043f595((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar7 = FUN_0043f595((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = uVar6 - uVar7;
    }
    break;
  case 9:
    if ((bVar1 == 0xff) || (bVar2 == 0xff)) {
      uVar8 = FUN_004071b9(param_2,(uint)bVar1);
      local_8 = FUN_004071b9(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      uVar6 = FUN_0043f631((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar7 = FUN_0043f631((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = uVar6 - uVar7;
    }
    break;
  case 10:
    if ((bVar1 == 0xff) || (param_3 = (uint)bVar2, param_3 == 0xff)) {
      uVar8 = FUN_004071ea(param_2,param_3);
      local_8 = FUN_004071ea(param_1,(int)((ulonglong)uVar8 >> 0x20));
      local_8 = (int)uVar8 - local_8;
    }
    else {
      uVar6 = FUN_0043f67f((int *)(&DAT_004b2c50 + (uint)bVar2 * 0x24));
      uVar7 = FUN_0043f67f((int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      local_8 = uVar6 - uVar7;
    }
    break;
  default:
    local_8 = 0;
  }
  return local_8;
}

