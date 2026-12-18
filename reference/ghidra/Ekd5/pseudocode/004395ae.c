/* Ghidra pseudocode, not original source. Address: 004395ae */

uint __thiscall FUN_004395ae(void *this,byte param_1,byte param_2)

{
  undefined1 uVar1;
  byte bVar2;
  bool bVar3;
  char cVar4;
  int iVar5;
  undefined2 *puVar6;
  uint uVar7;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  uint uVar8;
  int iVar9;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  uint uVar10;
  byte *local_a4;
  undefined2 local_9c [2];
  uint local_98;
  uint local_94;
  undefined *local_90;
  undefined4 local_8c;
  uint local_88;
  uint local_84;
  byte local_80 [116];
  uint local_c;
  uint local_8;
  
  iVar9 = *(int *)this;
  iVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  local_90 = &DAT_004a1b68 + iVar5 * 0x48;
  puVar6 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  local_9c[0] = *puVar6;
  FUN_00435991((byte *)local_9c);
  uVar1 = FUN_00418c90((int)(&DAT_004af4c0 + (uint)param_2 * 0x46));
  local_94 = CONCAT31(local_94._1_3_,uVar1);
  uVar1 = FUN_00425b50((int)(&DAT_004af4c0 + (uint)param_2 * 0x46));
  local_c = CONCAT31(local_c._1_3_,uVar1);
  local_a4 = local_80;
  bVar2 = FUN_00439522(param_2);
  local_98 = 0;
  iVar5 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
  uVar7 = FUN_0040721b(local_90,extraout_EDX);
  local_84 = CONCAT31(local_84._1_3_,(char)((uint)(iVar5 * 100) / uVar7));
  local_8c = 0;
  for (local_98 = 0; local_98 < 0x74; local_98 = local_98 + 1) {
    local_80[local_98] = 0xff;
  }
  if (((local_94 & 0xff) != 0xff) && (bVar2 != 0)) {
    local_a4 = FUN_00435aad(this,(uint)bVar2,param_1,bVar2,(char)local_c,local_80,0xff,0xff);
  }
  if (((local_94 & 0xff) == 0xff) ||
     (iVar5 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2), iVar5 != 0)) {
    local_88 = 0;
    local_8 = 0;
    switch(param_2) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        local_8 = FUN_0043bfaa(this,(int *)(&DAT_004b2c50 + (uint)param_1 * 0x24),local_90,param_2,0
                              );
        uVar7 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        if (local_8 < uVar7) {
          uVar8 = local_8 * 10;
          uVar7 = FUN_0040721b(local_90,extraout_EDX_00);
          if (uVar8 / uVar7 < 3) {
            uVar10 = local_8 * 10;
            uVar7 = FUN_0040721b(local_90,uVar8 % uVar7);
            if (uVar10 / uVar7 == 0) {
              local_88 = 1;
            }
            else {
              local_88 = 10;
            }
          }
          else {
            local_88 = 0x1e;
          }
          switch(param_2) {
          case 0x14:
            uVar7 = FUN_00472c90((int)this);
            uVar8 = FUN_0040721b(&DAT_004a1b68 + *(int *)this * 0x48,extraout_EDX_01);
            if (uVar7 < uVar8) {
              local_88 = local_88 + 5;
            }
            bVar3 = FUN_0043a1f4(this);
            if (CONCAT31(extraout_var,bVar3) != 0) {
              local_88 = local_88 + 10;
            }
            break;
          case 0x21:
          case 0x22:
            if (0x27 < (local_84 & 0xff)) {
              local_88 = local_88 + 8;
            }
            break;
          case 0x23:
          case 0x24:
            iVar5 = 1;
            uVar7 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
            iVar9 = FUN_0045f670(this);
            iVar9 = FUN_0045afca(iVar9,uVar7,iVar5);
            if (iVar9 == 0) {
              local_88 = local_88 + 10;
            }
          }
        }
        else {
          local_88 = 0x4c;
        }
        if ((local_c & 0xff) != 0) {
          local_88 = FUN_00438d96(local_a4,local_88,0,*(byte *)((int)this + 4),param_2);
        }
      }
      break;
    case 0x16:
      iVar5 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar5 == 0) {
        local_88 = 0;
      }
      else {
        uVar7 = FUN_00472840((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 4) * 0x24));
        uVar8 = FUN_0040724a(&DAT_004a1b68 + iVar9 * 0x48,extraout_EDX_02);
        if ((uVar7 <= uVar8 / 5) &&
           (uVar7 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_1 * 0x24)), 0x1d < uVar7)) {
          local_88 = 0x14;
        }
      }
      break;
    case 0x1f:
    case 0x20:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        uVar7 = FUN_0043b73f(&DAT_004b2c50 + (uint)*(byte *)((int)this + 4) * 0x24,0,
                             (int)(&DAT_004b2c50 + (uint)param_1 * 0x24),param_2);
        if (0x22 < uVar7) {
          local_88 = 0xf;
          if (0x4f < (local_84 & 0xff)) {
            local_88 = 0x1e;
          }
          if ((local_c & 0xff) != 0) {
            local_88 = FUN_00438d96(local_a4,local_88,0,*(byte *)((int)this + 4),param_2);
          }
        }
      }
      break;
    case 0x25:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        uVar7 = FUN_004077d0((int)local_90);
        switch(uVar7 & 0xff) {
        case 8:
        case 9:
        case 10:
        case 0xb:
        case 0x12:
        case 0x13:
        case 0x14:
          uVar7 = FUN_0043b73f(&DAT_004b2c50 + (uint)*(byte *)((int)this + 4) * 0x24,0,
                               (int)(&DAT_004b2c50 + (uint)param_1 * 0x24),param_2);
          if ((0x3b < uVar7) && (local_88 = 0xf, 0x4f < (local_84 & 0xff))) {
            local_88 = 0x16;
          }
        }
      }
      break;
    case 0x27:
    case 0x28:
    case 0x2b:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        bVar3 = FUN_0043a1f4((uint *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        if (CONCAT31(extraout_var_00,bVar3) == 0) {
          local_88 = 0;
        }
        else {
          local_88 = 0x32;
          if (param_2 == 0x28) {
            local_88 = 0x37;
          }
          else if (param_2 == 0x2b) {
            local_88 = 0x3c;
          }
        }
      }
      break;
    case 0x29:
    case 0x2a:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        bVar3 = FUN_0043a1f4((uint *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        if (CONCAT31(extraout_var_01,bVar3) == 0) {
          local_88 = 0;
        }
        else {
          local_88 = 0x32;
        }
        if ((local_c & 0xff) != 0) {
          local_88 = FUN_00438d96(local_a4,local_88,1,*(byte *)((int)this + 4),param_2);
        }
      }
      break;
    case 0x2c:
    case 0x2d:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        uVar7 = FUN_00472840((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        uVar8 = FUN_0040724a(local_90,extraout_EDX_03);
        if (uVar7 <= uVar8 / 5) {
          uVar7 = FUN_00472840((int)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 4) * 0x24));
          bVar2 = FUN_00425ad0((int)(&DAT_004af4c0 + (uint)param_2 * 0x46));
          if (bVar2 + 6 <= uVar7) {
            cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
            if (cVar4 == '\t') {
              local_88 = 1;
            }
            else {
              iVar9 = FUN_0043ffed((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
              if ((iVar9 == 0) && (iVar9 = FUN_00407a09(local_90,extraout_EDX_04,'<'), iVar9 == 0))
              {
                cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
                if (cVar4 == '\0') {
                  local_88 = 6;
                }
              }
              else {
                local_88 = 0xc;
              }
            }
          }
        }
      }
      break;
    case 0x2e:
    case 0x2f:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        local_88 = 5;
        cVar4 = FUN_0041e030((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        if (cVar4 == '\x02') {
          cVar4 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          if ((cVar4 != '\x03') &&
             (cVar4 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24)), cVar4 != '\x02')) {
            local_88 = local_88 + 0x19;
          }
        }
        else if (cVar4 == '\x04') {
          iVar9 = FUN_0043ffed((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          if (iVar9 != 0) {
            local_88 = local_88 + 0x1e;
          }
        }
        else if (cVar4 == '\b') {
          local_88 = local_88 + 0x23;
        }
        if ((local_c & 0xff) != 0) {
          local_88 = FUN_00438d96(local_a4,local_88,5,*(byte *)((int)this + 4),param_2);
        }
      }
      break;
    case 0x39:
      iVar9 = FUN_004390ef(*(byte *)((int)this + 4),param_1,param_2);
      if (iVar9 == 0) {
        local_88 = 0;
      }
      else {
        cVar4 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24));
        if ((cVar4 == '\x03') ||
           (cVar4 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)param_1 * 0x24)), cVar4 == '\x02')) {
          local_88 = 0;
        }
        else {
          cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
          if (cVar4 == '\t') {
            local_88 = 0;
          }
          else {
            cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
            if (cVar4 == '\0') {
              local_88 = 0xf;
            }
            else {
              cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
              if (cVar4 == '\x13') {
                local_88 = 0xf;
              }
              else {
                cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
                if (cVar4 == '\x05') {
                  local_88 = FUN_0047fb13(4);
                  local_88 = local_88 + 10;
                }
                else {
                  cVar4 = FUN_0043b470((int *)(&DAT_004b2c50 + (uint)param_1 * 0x24));
                  if (cVar4 == '\b') {
                    local_88 = 10;
                  }
                  else {
                    local_88 = FUN_0047fb13(5);
                  }
                }
              }
            }
          }
        }
      }
    }
  }
  else {
    local_88 = 0;
  }
  return local_88;
}

