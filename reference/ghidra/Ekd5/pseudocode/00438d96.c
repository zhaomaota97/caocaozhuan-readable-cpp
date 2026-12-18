/* Ghidra pseudocode, not original source. Address: 00438d96 */

int __cdecl FUN_00438d96(byte *param_1,int param_2,undefined1 param_3,byte param_4,byte param_5)

{
  int iVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  int iVar8;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  int local_18;
  int local_8;
  
  local_8 = 0;
  if (*param_1 == 0xff) {
    if (param_2 < 5) {
      param_2 = 0;
    }
    else {
      param_2 = param_2 + -4;
    }
  }
  else {
    for (; *param_1 != 0xff; param_1 = param_1 + 1) {
      iVar1 = local_8;
      switch(param_3) {
      case 0:
        if (param_5 == 0xff) {
          iVar8 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*param_1 * 0x24));
          uVar7 = FUN_0043bc4b(&DAT_004b2c50 + (uint)param_4 * 0x24,
                               (int)(&DAT_004a1b68 + iVar8 * 0x48),0,0);
          uVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24));
          if (uVar7 < uVar5) {
            uVar5 = FUN_0040721b(&DAT_004a1b68 + iVar8 * 0x48,extraout_EDX);
            if ((uVar7 * 10) / uVar5 != 0) {
              iVar1 = local_8 + 4;
            }
          }
          else {
            iVar1 = local_8 + 10;
          }
        }
        else {
          iVar8 = FUN_004390ef(param_4,*param_1,param_5);
          if (iVar8 != 0) {
            bVar3 = *param_1;
            bVar2 = FUN_0041c310((int)(&DAT_004b2c50 + (uint)param_4 * 0x24));
            iVar1 = local_8 + 3;
            if (bVar3 == bVar2) {
              iVar1 = local_8 + 6;
            }
          }
        }
        break;
      case 1:
        iVar8 = FUN_004390ef(param_4,*param_1,param_5);
        if (iVar8 != 0) {
          iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24));
          iVar6 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*param_1 * 0x24));
          uVar7 = FUN_0040721b(&DAT_004a1b68 + iVar6 * 0x48,extraout_EDX_00);
          if ((uint)(iVar8 * 100) / uVar7 < 0x3c) {
            iVar1 = local_8 + 5;
          }
        }
        break;
      case 2:
        iVar8 = FUN_004390ef(param_4,*param_1,param_5);
        if ((iVar8 != 0) &&
           (bVar3 = FUN_0041df90((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24)), bVar3 < 4)) {
          iVar1 = local_8 + 3;
        }
        break;
      case 3:
        iVar8 = FUN_004390ef(param_4,*param_1,param_5);
        if ((iVar8 != 0) &&
           (bVar3 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24)), bVar3 < 4)) {
          iVar1 = local_8 + 3;
        }
        break;
      case 4:
        iVar8 = FUN_004390ef(param_4,*param_1,param_5);
        if ((iVar8 != 0) &&
           (bVar3 = FUN_0041dfb0((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24)), bVar3 < 4)) {
          iVar1 = local_8 + 3;
        }
        break;
      case 5:
        iVar8 = FUN_004390ef(param_4,*param_1,param_5);
        if ((iVar8 != 0) &&
           (cVar4 = FUN_0041e030((int)(&DAT_004b2c50 + (uint)*param_1 * 0x24)), cVar4 != '\0')) {
          iVar1 = local_8 + 3;
        }
      }
      local_8 = iVar1;
    }
  }
  if (param_2 + local_8 < 1) {
    local_18 = 0;
  }
  else {
    local_18 = param_2 + local_8;
  }
  return local_18;
}

