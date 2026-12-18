/* Ghidra pseudocode, not original source. Address: 004143c2 */

undefined4 __cdecl FUN_004143c2(void *param_1)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined4 uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  undefined3 extraout_var;
  int iVar9;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  byte local_2e;
  undefined1 local_2d;
  byte local_2c;
  undefined1 local_28;
  uint local_1c;
  uint local_18;
  uint local_14;
  byte local_10;
  
  uVar4 = FUN_004183f7(param_1,0x17);
  if ((uVar4 & 0xffff) == 0x8000) {
    uVar5 = 5;
  }
  else {
    uVar6 = FUN_004183f7(param_1,0x49);
    local_14 = uVar6 & 0xffff;
    if ((uVar6 & 0xffff) == 0x8000) {
      uVar5 = 5;
    }
    else {
      uVar7 = FUN_004183f7(param_1,0x26);
      local_1c = uVar7 & 0xffff;
      if ((uVar7 & 0xffff) == 0x8000) {
        uVar5 = 5;
      }
      else {
        uVar8 = FUN_004183f7(param_1,2);
        if ((uVar8 & 0xffff) == 0x8000) {
          uVar5 = 5;
        }
        else if (((uVar4 & 0xffff) == 0xffff) || (0x67 < (uVar4 & 0xffff))) {
          uVar5 = 0;
        }
        else {
          if ((uVar6 & 0xffff) == 0xffff) {
            local_14 = 0;
          }
          if ((uVar7 & 0xffff) == 0xffff) {
            local_1c = 0;
          }
          uVar4 = uVar4 & 0xffff;
          local_18 = local_14 & 0xff;
          uVar6 = FUN_0040c14f();
          bVar1 = FUN_0040c74c((uint)(&DAT_004a1140 + uVar4 * 0x19));
          if ((CONCAT31(extraout_var,bVar1) != 0) && (local_14 == 0)) {
            iVar9 = FUN_0040c76e((uint)(&DAT_004a1140 + uVar4 * 0x19));
            if (iVar9 == 0) {
              if ((uVar6 & 0xff) < 0x24) {
                local_18 = (uint)(byte)((char)((uVar6 & 0xff) % 0xc >> 2) + 1);
              }
              else {
                local_18 = 3;
              }
            }
            else {
              if (((int)(uVar6 & 0xff) >> 2) + 1U < 10) {
                local_2c = (char)((int)(uVar6 & 0xff) >> 2) + 1;
              }
              else {
                local_2c = 9;
              }
              local_18 = (uint)local_2c;
            }
          }
          bVar1 = FUN_0040b922();
          if (CONCAT31(extraout_var_00,bVar1) == 0) {
            FUN_0040beb8(uVar4);
            FUN_0042f699(2);
            uVar6 = FUN_0040c6ea((uint)(&DAT_004a1140 + uVar4 * 0x19));
            local_10 = (byte)uVar4;
            if ((uVar6 & 0xff) == 3) {
              FUN_0040da45(&DAT_004b0770,local_10);
            }
            else {
              iVar9 = FUN_0040c76e((uint)(&DAT_004a1140 + uVar4 * 0x19));
              bVar2 = (-(iVar9 != 0) & 6U) + 3;
              local_28 = 0;
              if (bVar2 <= local_18) {
                local_28 = 0xff;
                local_18._0_1_ = bVar2;
              }
              uVar6 = FUN_0040c6ea((uint)(&DAT_004a1140 + uVar4 * 0x19));
              if ((uVar6 & 0xff) == 2) {
                local_2d = 0xff;
              }
              else {
                local_2d = local_28;
              }
              uVar6 = FUN_0040c6ea((uint)(&DAT_004a1140 + uVar4 * 0x19));
              if ((uVar6 & 0xff) == 2) {
                local_2e = 0xff;
              }
              else {
                local_2e = (byte)local_18;
              }
              FUN_0040d79c(&DAT_004b0770,local_10,local_2e,local_2d);
            }
          }
          else {
            FUN_0045991b(&DAT_004b5df0,uVar4,(byte)local_18,local_1c,uVar8 & 0xffff,1);
          }
          uVar3 = FUN_00409600((int)(&DAT_004a1140 + uVar4 * 0x19));
          if (CONCAT31(extraout_var_01,uVar3) != 0) {
            FUN_0041a1b0(uVar4 + 3,1);
          }
          uVar5 = 1;
        }
      }
    }
  }
  return uVar5;
}

