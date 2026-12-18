/* Ghidra pseudocode, not original source. Address: 0040379b */

uint __thiscall FUN_0040379b(void *this,uint param_1)

{
  byte bVar1;
  undefined2 uVar2;
  int iVar3;
  uint uVar4;
  uint uVar5;
  undefined2 extraout_var;
  uint uVar6;
  int local_24;
  int local_20;
  int local_1c;
  int local_18;
  int local_10;
  
  bVar1 = FUN_004065d0(*(int *)((int)this + 8));
  uVar6 = (uint)bVar1;
  iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  bVar1 = FUN_004065d0((int)(&DAT_004a1b68 + iVar3 * 0x48));
  uVar4 = (uint)bVar1;
  if (*(int *)((int)this + 0x600) == 0) {
    uVar6 = 0;
  }
  else {
    uVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
    if (*(uint *)((int)this + (param_1 & 0xff) * 4 + 0x84) < uVar5) {
      if (uVar6 < uVar4) {
        if ((uVar4 - uVar6) * 2 + 8 < 0x65) {
          local_20 = (uVar4 - uVar6) * 2 + 8;
        }
        else {
          local_20 = 100;
        }
        local_10 = local_20;
      }
      else {
        iVar3 = FUN_0047fa9e(8,uVar6 - uVar4);
        if (iVar3 == 0) {
          local_24 = 1;
        }
        else {
          local_24 = FUN_0047fa9e(8,uVar6 - uVar4);
        }
        local_10 = local_24;
      }
    }
    else {
      if (uVar6 < uVar4) {
        if ((uVar4 - uVar6) * 8 + 0x20 < 0xc9) {
          local_18 = (uVar4 - uVar6) * 8 + 0x20;
        }
        else {
          local_18 = 200;
        }
        local_10 = local_18;
      }
      else {
        uVar5 = FUN_0047fa9e(0x20,(uVar6 - uVar4) * 4);
        if (uVar5 < 10) {
          local_1c = 10;
        }
        else {
          local_1c = FUN_0047fa9e(0x20,(uVar6 - uVar4) * 4);
        }
        local_10 = local_1c;
      }
      iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
      uVar2 = FUN_00406630(0x492f90);
      if (iVar3 == CONCAT22(extraout_var,uVar2)) {
        local_10 = local_10 << 1;
      }
    }
    uVar6 = FUN_004072bd(*(void **)((int)this + 8),this);
    uVar6 = ((uVar6 & 0xff) * local_10) / 10;
  }
  return uVar6;
}

