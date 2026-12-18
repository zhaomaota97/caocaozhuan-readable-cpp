/* Ghidra pseudocode, not original source. Address: 0043bfaa */

uint __thiscall FUN_0043bfaa(void *this,int *param_1,void *param_2,byte param_3,int param_4)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  int iVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined4 extraout_EDX;
  uint extraout_EDX_00;
  uint extraout_EDX_01;
  undefined4 extraout_EDX_02;
  int local_c;
  uint local_8;
  
  local_8 = 0;
  iVar5 = FUN_00449bac(param_3);
  if ((iVar5 != 0) || (bVar1 = FUN_00449c36(param_3), CONCAT31(extraout_var,bVar1) != 0)) {
    if ((param_4 == 0) &&
       (bVar1 = FUN_0043b4b0(this,(int)param_1,'\x02',param_3), CONCAT31(extraout_var_00,bVar1) == 0
       )) {
      local_8 = 0;
    }
    else {
      iVar5 = 0;
      bVar2 = FUN_0041c2b0((int)param_1);
      iVar5 = FUN_00420422(param_3,*(byte *)((int)this + 4),bVar2,iVar5);
      if (iVar5 == 0) {
        local_8 = 0;
      }
      else if ((param_3 == 0x15) || (param_3 == 9)) {
        local_8 = FUN_00472c90((int)param_1);
      }
      else {
        uVar6 = FUN_0043f5e3(this);
        uVar7 = FUN_0043f5e3(param_1);
        uVar8 = FUN_0043e3f0(this);
        local_8 = (uVar8 & 0xff) + 0x19;
        switch(param_3) {
        case 0:
        case 3:
        case 5:
        case 8:
        case 0xb:
        case 0xf:
        case 0x11:
        case 0x14:
        case 0x21:
        case 0x40:
          local_c = 7;
          break;
        case 1:
        case 4:
        case 6:
        case 0x10:
        case 0x12:
          local_c = 9;
          break;
        case 2:
        case 7:
        case 10:
        case 0xd:
        case 0x16:
        case 0x23:
          local_c = 5;
          break;
        default:
          local_c = 0;
          break;
        case 0xc:
        case 0x22:
          local_c = 4;
          break;
        case 0xe:
        case 0x24:
          local_c = 2;
          break;
        case 0x13:
        case 0x26:
          local_c = 0xc;
          break;
        case 0x41:
          local_c = 10;
        }
        if (uVar6 < uVar7) {
          local_8 = FUN_0047fa9e(local_8,(uVar7 - uVar6) / 3);
        }
        else {
          local_8 = local_8 + (uVar6 - uVar7) / 3;
        }
        local_8 = (local_8 * local_c) / 10;
        uVar3 = FUN_00406610((int)param_2);
        switch(uVar3) {
        case 0x27:
        case 0x2a:
        case 0x2b:
          local_8 = (local_8 * 0xb) / 10;
          break;
        case 0x31:
        case 0x32:
          local_8 = (local_8 * 0xd) / 10;
        }
        if ((param_3 == 0x14) && (cVar4 = FUN_0043b470(this), cVar4 == '\f')) {
          local_8 = local_8 << 1;
        }
        cVar4 = FUN_0043e320((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
        if ((cVar4 == '\0') &&
           (iVar5 = FUN_00407a09(&DAT_004a1b68 + *(int *)this * 0x48,extraout_EDX,'/'), iVar5 != 0))
        {
          bVar2 = FUN_00407af2(&DAT_004a1b68 + *(int *)this * 0x48,this,'/');
          local_8 = local_8 + (bVar2 * local_8) / 100;
        }
        cVar4 = FUN_0043e320((int)(&DAT_004af4c0 + (uint)param_3 * 0x46));
        uVar6 = extraout_EDX_00;
        if ((cVar4 == '\x02') &&
           (iVar5 = FUN_00407a09(&DAT_004a1b68 + *(int *)this * 0x48,extraout_EDX_00,'0'),
           uVar6 = extraout_EDX_01, iVar5 != 0)) {
          bVar2 = FUN_00407af2(&DAT_004a1b68 + *(int *)this * 0x48,extraout_EDX_01,'0');
          uVar6 = local_8 + (bVar2 * local_8) / 100;
          local_8 = uVar6;
        }
        iVar5 = FUN_00407a09(param_2,uVar6,';');
        if (iVar5 != 0) {
          bVar2 = FUN_00407af2(param_2,extraout_EDX_02,';');
          local_8 = local_8 - (bVar2 * local_8) / 100;
        }
        if (param_4 == 0) {
          uVar6 = FUN_0047fb13(7);
          if (uVar6 < 3) {
            local_8 = FUN_0047fa9e(local_8,uVar6);
          }
          else {
            local_8 = (local_8 - 2) + uVar6;
          }
        }
        if (local_8 == 0) {
          local_8 = 1;
        }
        if (param_3 == 0x16) {
          uVar6 = FUN_00472840((int)param_1);
          if (uVar6 < local_8) {
            local_8 = FUN_00472840((int)param_1);
          }
        }
        else {
          uVar6 = FUN_00472c90((int)param_1);
          if (uVar6 < local_8) {
            local_8 = FUN_00472c90((int)param_1);
          }
        }
      }
    }
  }
  return local_8;
}

