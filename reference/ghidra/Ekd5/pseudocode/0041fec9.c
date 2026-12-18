/* Ghidra pseudocode, not original source. Address: 0041fec9 */

undefined4 __cdecl FUN_0041fec9(byte param_1,uint param_2,int param_3)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  int iVar4;
  undefined *puVar5;
  uint uVar6;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 local_8;
  
  iVar4 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
  puVar5 = &DAT_004a1b68 + iVar4 * 0x48;
  local_8 = 1;
  if (param_1 < 0x44) {
    uVar6 = (uint)(&switchD_0041ff1d::switchdataD_004203de)[param_1];
    switch(param_1) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
      bVar1 = FUN_0044a1d4(0x4b3d08);
      if (1 < bVar1) {
        if (param_3 != 0) {
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
      break;
    case 0x3e:
      uVar6 = FUN_00472c90((int)(&DAT_004b2c50 + (param_2 & 0xff) * 0x24));
      if (uVar6 < 3) {
        if (param_3 != 0) {
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
      break;
    case 0x40:
      iVar4 = FUN_00407a09(puVar5,uVar6,'2');
      if ((iVar4 == 0) || (bVar1 = FUN_00407af2(puVar5,extraout_EDX,'2'), bVar1 != param_1)) {
        bVar1 = 0;
        while ((bVar1 < 0x68 &&
               ((cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), cVar2 != '2' ||
                (bVar3 = FUN_0041dd70((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), bVar3 != param_1))
               ))) {
          bVar1 = bVar1 + 1;
        }
        if (param_3 != 0) {
          FUN_0045f710(&DAT_004a1140 + (uint)bVar1 * 0x19);
          FUN_0045f710(&DAT_004af4c0 + (uint)param_1 * 0x46);
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
      else {
        bVar1 = FUN_0044a1d4(0x4b3d08);
        if (bVar1 < 2) {
          if (param_3 != 0) {
            FUN_0042f699(2);
          }
          local_8 = 0;
        }
      }
      break;
    case 0x41:
      iVar4 = FUN_00407a09(puVar5,uVar6,'2');
      if ((iVar4 == 0) || (bVar1 = FUN_00407af2(puVar5,extraout_EDX_00,'2'), bVar1 != param_1)) {
        bVar1 = 0;
        while ((bVar1 < 0x68 &&
               ((cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), cVar2 != '2' ||
                (bVar3 = FUN_0041dd70((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), bVar3 != param_1))
               ))) {
          bVar1 = bVar1 + 1;
        }
        if (param_3 != 0) {
          FUN_0045f710(&DAT_004a1140 + (uint)bVar1 * 0x19);
          FUN_0045f710(&DAT_004af4c0 + (uint)param_1 * 0x46);
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
      else {
        cVar2 = FUN_0044a1d4(0x4b3d08);
        if (cVar2 != '\0') {
          if (param_3 != 0) {
            FUN_0042f699(2);
          }
          local_8 = 0;
        }
      }
      break;
    case 0x42:
      iVar4 = FUN_00407a09(puVar5,uVar6,'2');
      if ((iVar4 == 0) || (bVar1 = FUN_00407af2(puVar5,extraout_EDX_01,'2'), bVar1 != param_1)) {
        bVar1 = 0;
        while ((bVar1 < 0x68 &&
               ((cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), cVar2 != '2' ||
                (bVar3 = FUN_0041dd70((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), bVar3 != param_1))
               ))) {
          bVar1 = bVar1 + 1;
        }
        if (param_3 != 0) {
          FUN_0045f710(&DAT_004a1140 + (uint)bVar1 * 0x19);
          FUN_0045f710(&DAT_004af4c0 + (uint)param_1 * 0x46);
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
      else {
        cVar2 = FUN_0044a1d4(0x4b3d08);
        if (cVar2 != '\x01') {
          if (param_3 != 0) {
            FUN_0042f699(2);
          }
          local_8 = 0;
        }
      }
      break;
    case 0x43:
      iVar4 = FUN_00407a09(puVar5,uVar6,'2');
      if ((iVar4 == 0) || (bVar1 = FUN_00407af2(puVar5,extraout_EDX_02,'2'), bVar1 != param_1)) {
        bVar1 = 0;
        while ((bVar1 < 0x68 &&
               ((cVar2 = FUN_00409540((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), cVar2 != '2' ||
                (bVar3 = FUN_0041dd70((int)(&DAT_004a1140 + (uint)bVar1 * 0x19)), bVar3 != param_1))
               ))) {
          bVar1 = bVar1 + 1;
        }
        if (param_3 != 0) {
          FUN_0045f710(&DAT_004a1140 + (uint)bVar1 * 0x19);
          FUN_0045f710(&DAT_004af4c0 + (uint)param_1 * 0x46);
          FUN_0042f699(2);
        }
        local_8 = 0;
      }
    }
  }
  return local_8;
}

