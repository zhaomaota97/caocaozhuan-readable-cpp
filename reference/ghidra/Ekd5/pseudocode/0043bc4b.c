/* Ghidra pseudocode, not original source. Address: 0043bc4b */

uint __thiscall FUN_0043bc4b(void *this,int param_1,int param_2,int param_3)

{
  char cVar1;
  bool bVar2;
  undefined1 uVar3;
  byte bVar4;
  int iVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined3 extraout_var;
  int *piVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  char cVar10;
  uint local_40;
  uint local_3c;
  uint local_38;
  uint local_8;
  
  iVar5 = FUN_0040be7d(param_1);
  uVar6 = FUN_0043e4d6(iVar5);
  if ((uVar6 & 0xff) == 0xff) {
    local_8 = 0;
  }
  else {
    piVar9 = (int *)(&DAT_004b2c50 + (uVar6 & 0xff) * 0x24);
    uVar6 = FUN_0043f84d(this);
    uVar7 = FUN_0043f84d(piVar9);
    cVar1 = FUN_0043b470(piVar9);
    uVar8 = FUN_0043f4fe(this);
    uVar6 = (uVar8 * (uVar6 & 0xff)) / 10;
    uVar8 = FUN_0043f595(piVar9);
    uVar7 = (uVar8 * (uVar7 & 0xff)) / 10;
    if ((param_2 == 0) ||
       (bVar2 = FUN_0043b4b0(this,(int)piVar9,'\x01',0xff), CONCAT31(extraout_var,bVar2) != 0)) {
      uVar8 = FUN_0043e3f0(this);
      local_8 = (uVar8 & 0xff) + 0x19;
      if (uVar6 < uVar7) {
        local_8 = FUN_0047fa9e(local_8,uVar7 - uVar6 >> 1);
        if (local_8 == 0) {
          local_8 = 1;
        }
      }
      else {
        local_8 = local_8 + (uVar6 - uVar7 >> 1);
      }
      uVar3 = FUN_0043b470(this);
      switch(uVar3) {
      case 1:
        if (cVar1 == '\x03') {
          local_38 = (local_8 * 3) / 5;
          if (local_38 == 0) {
            local_38 = 1;
          }
          local_8 = local_38;
        }
        else if ((cVar1 == '\x02') || (cVar1 == '\x05')) {
          local_8 = local_8 * 3 >> 1;
        }
        break;
      case 2:
      case 4:
      case 5:
        if (((cVar1 == '\x03') || (cVar1 == '\x11')) || (cVar1 == '\x10')) {
          local_8 = local_8 * 3 >> 1;
        }
        cVar10 = '=';
        iVar5 = FUN_0045f670(piVar9);
        iVar5 = FUN_00407a09(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX,cVar10);
        if (iVar5 != 0) {
          cVar10 = '=';
          iVar5 = FUN_0045f670(piVar9);
          bVar4 = FUN_00407af2(&DAT_004a1b68 + iVar5 * 0x48,extraout_EDX_00,cVar10);
          local_8 = local_8 - (bVar4 * local_8) / 100;
        }
      }
      if ((cVar1 == '\x03') &&
         (iVar5 = FUN_00407a09(&DAT_004a1b68 + *(int *)this * 0x48,this,'-'), iVar5 != 0)) {
        bVar4 = FUN_00407af2(&DAT_004a1b68 + *(int *)this * 0x48,extraout_EDX_01,'-');
        local_8 = local_8 + (bVar4 * local_8) / 100;
      }
      if (param_3 != 0) {
        if (local_8 * 3 >> 2 == 0) {
          local_3c = 1;
        }
        else {
          local_3c = local_8 * 3 >> 2;
        }
        local_8 = local_3c;
      }
      if (param_2 != 0) {
        uVar6 = FUN_0047fb13(7);
        if (uVar6 < 3) {
          local_40 = FUN_0047fa9e(local_8,uVar6);
          if (local_40 == 0) {
            local_40 = 1;
          }
          local_8 = local_40;
        }
        else {
          local_8 = (local_8 - 2) + uVar6;
        }
      }
      uVar6 = FUN_00472c90((int)piVar9);
      if (uVar6 < local_8) {
        local_8 = FUN_00472c90((int)piVar9);
      }
    }
    else {
      local_8 = 0;
    }
  }
  return local_8;
}

