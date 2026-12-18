/* Ghidra pseudocode, not original source. Address: 0043b50d */

uint __thiscall FUN_0043b50d(void *this,int param_1,int param_2)

{
  byte bVar1;
  int *piVar2;
  int iVar3;
  int iVar4;
  undefined *puVar5;
  undefined3 extraout_var;
  uint uVar6;
  uint uVar7;
  int *this_00;
  undefined4 extraout_EDX;
  uint uVar8;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 uVar9;
  undefined4 extraout_EDX_04;
  byte local_2e;
  uint local_14;
  
  if (param_1 == 0) {
    bVar1 = *(byte *)((int)this + 4);
    local_2e = FUN_0041c2b0(param_2);
  }
  else {
    bVar1 = FUN_0041c2b0(param_2);
    local_2e = *(byte *)((int)this + 4);
  }
  piVar2 = (int *)(&DAT_004b2c50 + (uint)bVar1 * 0x24);
  this_00 = (int *)(&DAT_004b2c50 + (uint)local_2e * 0x24);
  iVar3 = FUN_0045f670(piVar2);
  iVar4 = FUN_0045f670(this_00);
  puVar5 = &DAT_004a1b68 + iVar4 * 0x48;
  iVar4 = FUN_0044005d(piVar2);
  if ((iVar4 == 0) || (iVar4 = FUN_00407a09(puVar5,extraout_EDX,'8'), iVar4 == 0)) {
    bVar1 = FUN_004066e0(this_00,8);
    if (CONCAT31(extraout_var,bVar1) == 0) {
      uVar6 = FUN_0043f631(piVar2);
      uVar7 = FUN_0043f631(this_00);
      uVar8 = uVar7 << 1;
      if (uVar6 < uVar8) {
        if (uVar6 < uVar7) {
          if (uVar6 < uVar7 >> 1) {
            iVar4 = FUN_0047fa9e(uVar6,uVar7 / 3);
            uVar8 = (uint)((ulonglong)(uint)(iVar4 * 0x1e) % ((ulonglong)uVar7 / 3));
            local_14 = (int)((ulonglong)(uint)(iVar4 * 0x1e) / ((ulonglong)uVar7 / 3)) + 0x1e;
          }
          else {
            iVar4 = FUN_0047fa9e(uVar6,uVar7 >> 1);
            uVar8 = (uint)(iVar4 * 0x1e) % (uVar7 >> 1);
            local_14 = (uint)(iVar4 * 0x1e) / (uVar7 >> 1) + 0x3c;
          }
        }
        else {
          iVar4 = FUN_0047fa9e(uVar6,uVar7);
          uVar8 = (uint)(iVar4 * 10) % uVar7;
          local_14 = (uint)(iVar4 * 10) / uVar7 + 0x5a;
        }
      }
      else {
        local_14 = 100;
      }
      iVar4 = FUN_00407a09(&DAT_004a1b68 + iVar3 * 0x48,uVar8,'\'');
      uVar9 = extraout_EDX_00;
      if (iVar4 != 0) {
        iVar4 = 100;
        bVar1 = FUN_00407af2(&DAT_004a1b68 + iVar3 * 0x48,extraout_EDX_00,'\'');
        local_14 = FUN_0047fa89(local_14,(uint)bVar1,iVar4);
        uVar9 = extraout_EDX_01;
      }
      iVar3 = FUN_00407a09(puVar5,uVar9,'5');
      uVar9 = extraout_EDX_02;
      if (iVar3 != 0) {
        bVar1 = FUN_00407af2(puVar5,extraout_EDX_02,'5');
        local_14 = FUN_0047fa9e(local_14,(uint)bVar1);
        uVar9 = extraout_EDX_03;
      }
      iVar3 = FUN_00407a09(puVar5,uVar9,'7');
      if (iVar3 != 0) {
        bVar1 = FUN_00407af2(puVar5,extraout_EDX_04,'7');
        local_14 = FUN_0047fa9e(local_14,(uint)bVar1);
      }
    }
    else {
      local_14 = 100;
    }
  }
  else {
    local_14 = 0;
  }
  return local_14;
}

