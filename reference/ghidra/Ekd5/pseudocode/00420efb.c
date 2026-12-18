/* Ghidra pseudocode, not original source. Address: 00420efb */

uint __thiscall FUN_00420efb(void *this,uint param_1)

{
  char cVar1;
  byte bVar2;
  undefined2 uVar3;
  uint uVar4;
  undefined2 extraout_var;
  int iVar5;
  uint uVar6;
  uint uVar7;
  int local_3c;
  int local_38;
  int local_34;
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  int local_10;
  
  local_10 = 0;
  cVar1 = FUN_00425ab0((int)(&DAT_004af4c0 + (uint)*(byte *)this * 0x46));
  if (*(int *)((int)this + 0x4a8) == 0) {
    uVar7 = 0;
  }
  else {
    if (cVar1 == '\0') {
      bVar2 = FUN_004065d0(*(int *)((int)this + 4));
      uVar7 = (uint)bVar2;
      iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
      bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar5 * 0x48));
      uVar4 = (uint)bVar2;
      iVar5 = FUN_00449bac(*(undefined1 *)this);
      if ((iVar5 == 0) || (*(char *)this == '\x16')) {
        if (uVar7 < uVar4) {
          if ((uVar4 - uVar7) * 4 + 10 < 0x65) {
            local_30 = (uVar4 - uVar7) * 4 + 10;
          }
          else {
            local_30 = 100;
          }
          local_10 = local_30;
        }
        else {
          uVar6 = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
          if (uVar6 < 5) {
            local_34 = 5;
          }
          else {
            local_34 = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
          }
          local_10 = local_34;
        }
      }
      else {
        uVar6 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
        if (*(uint *)((int)this + (param_1 & 0xff) * 4 + 0x84) < uVar6) {
          if (uVar7 < uVar4) {
            if ((uVar4 - uVar7) * 4 + 10 < 0x65) {
              local_28 = (uVar4 - uVar7) * 4 + 10;
            }
            else {
              local_28 = 100;
            }
            local_10 = local_28;
          }
          else {
            uVar6 = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
            if (uVar6 < 5) {
              local_2c = 5;
            }
            else {
              local_2c = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
            }
            local_10 = local_2c;
          }
        }
        else {
          if (uVar7 < uVar4) {
            if ((uVar4 - uVar7) * 8 + 0x20 < 0xc9) {
              local_20 = (uVar4 - uVar7) * 8 + 0x20;
            }
            else {
              local_20 = 200;
            }
            local_10 = local_20;
          }
          else {
            uVar6 = FUN_0047fa9e(0x20,(uVar7 - uVar4) * 4);
            if (uVar6 < 10) {
              local_24 = 10;
            }
            else {
              local_24 = FUN_0047fa9e(0x20,(uVar7 - uVar4) * 4);
            }
            local_10 = local_24;
          }
          iVar5 = FUN_0045f670((undefined4 *)
                               (&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
          uVar3 = FUN_00406630(0x492f90);
          if (iVar5 == CONCAT22(extraout_var,uVar3)) {
            local_10 = local_10 << 1;
          }
        }
      }
    }
    else if (cVar1 == '\x01') {
      bVar2 = FUN_004065d0(*(int *)((int)this + 4));
      uVar7 = (uint)bVar2;
      iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 0xc) * 0x24));
      bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar5 * 0x48));
      uVar4 = (uint)bVar2;
      if (uVar7 < uVar4) {
        if ((uVar4 - uVar7) * 4 + 10 < 0x65) {
          local_38 = (uVar4 - uVar7) * 4 + 10;
        }
        else {
          local_38 = 100;
        }
        local_10 = local_38;
      }
      else {
        uVar6 = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
        if (uVar6 < 5) {
          local_3c = 5;
        }
        else {
          local_3c = FUN_0047fa9e(10,uVar7 - uVar4 >> 1);
        }
        local_10 = local_3c;
      }
    }
    else if (cVar1 == '\x02') {
      local_10 = 0x14;
    }
    uVar7 = FUN_004072bd(*(void **)((int)this + 4),this);
    uVar7 = ((uVar7 & 0xff) * local_10) / 10;
  }
  return uVar7;
}

