/* Ghidra pseudocode, not original source. Address: 0045778f */

void FUN_0045778f(uint param_1,char param_2,int param_3,int param_4)

{
  ushort uVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  uint uVar5;
  undefined1 *puVar6;
  int iVar7;
  HGLOBAL pvVar8;
  undefined4 uVar9;
  char *pcVar10;
  byte *pbVar11;
  undefined4 *puVar12;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_EDX;
  uint uVar13;
  byte local_140;
  byte bStack_13f;
  byte *local_13c;
  uint local_138;
  undefined4 *local_134;
  uint local_130;
  uint local_12c;
  uint local_128;
  undefined4 *local_124;
  uint local_120;
  int local_11c [65];
  uint local_18;
  int *local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004856ae;
  local_10 = ExceptionList;
  local_14 = (int *)0x0;
  ExceptionList = &local_10;
  FUN_0045f710(&local_140);
  FUN_004032b0(local_11c);
  local_8 = 0;
  if (param_1 < 0x200) {
    local_130 = local_130 & 0xffffff00;
    while ((local_130 & 0xff) < 0x73) {
      uVar5 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_130 & 0xff) * 0x24));
      if (uVar5 == param_1) {
        local_12c = CONCAT31(local_12c._1_3_,(char)local_130);
        local_14 = (int *)(&DAT_004b2c50 + (local_130 & 0xff) * 0x24);
        break;
      }
      local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
    }
    if ((local_14 != (int *)0x0) && (cVar2 = FUN_00418c90((int)local_14), cVar2 == '\x02')) {
      puVar6 = (undefined1 *)FUN_00403360((int)local_14);
      FUN_004065a0(&local_140,puVar6);
      FUN_0045503f(&DAT_004b4250,local_140,bStack_13f);
      uVar1 = CONCAT11(bStack_13f,local_140);
      iVar7 = FUN_00451a93(0x4b4250);
      local_120 = (uVar1 & 0xff) - iVar7 / 0x30;
      iVar7 = FUN_00451aa4(0x4b4250);
      local_128 = (uint)bStack_13f - iVar7 / 0x30;
      local_13c = (byte *)(local_120 * 0x30);
      iVar7 = local_128 * 0x30;
      pvVar8 = (HGLOBAL)(iVar7 + 0x38);
      FUN_0041c2b0((int)local_14);
      uVar9 = FUN_0043fc48(local_14);
      local_18 = CONCAT31(local_18._1_3_,(char)uVar9);
      uVar3 = FUN_0043e320((int)local_14);
      if ((param_3 != 0) && ((param_2 != '\0' && (param_2 != '\v')))) {
        FUN_00403340(&DAT_004b1b18,8);
        FUN_0042c4e0();
      }
      switch(param_2) {
      case '\0':
        uVar13 = 3;
        uVar5 = 3;
        iVar7 = FUN_0047fa9e(local_128,1);
        bVar4 = (byte)iVar7;
        iVar7 = FUN_0047fa9e(local_120,1);
        FUN_0045218f(&DAT_004b4250,(byte)iVar7,bVar4,uVar5,uVar13);
        break;
      case '\x01':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_SPC_E5_0048bbd0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c,pvVar8,0x30,0x30,
                     CONCAT31((int3)((uint)extraout_ECX >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        break;
      case '\x02':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_SPC_E5_0048bbd0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        switch(uVar3) {
        case 0:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7200,0,4);
          FUN_0047fcfd(local_124,local_134,0x900);
          break;
        case 1:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
          FUN_0041ee53(0x30,0x30,(int)local_124,(int)local_134);
          break;
        case 2:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
          FUN_0047fcfd(local_124,local_134,0x900);
          break;
        case 3:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
          FUN_0047fcfd(local_124,local_134,0x900);
        }
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        uVar9 = FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c,pvVar8,0x30,0x30,
                     CONCAT31((int3)((uint)uVar9 >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        break;
      case '\x03':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_SPC_E5_0048bbd0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8400,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        uVar9 = FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c,pvVar8,0x30,0x30,
                     CONCAT31((int3)((uint)uVar9 >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        break;
      case '\x04':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_MOV_E5_0048bbe0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xba00,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        uVar9 = FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c,pvVar8,0x30,0x30,
                     CONCAT31((int3)((uint)uVar9 >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        break;
      case '\x05':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_ATK_E5_0048bbc0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        switch(uVar3) {
        case 0:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa900,0,4);
          FUN_0047fcfd(local_124,local_134,0x1000);
          break;
        case 1:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0041ee53(0x40,0x40,(int)local_124,(int)local_134);
          break;
        case 2:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
          FUN_0047fcfd(local_124,local_134,0x1000);
          break;
        case 3:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0047fcfd(local_124,local_134,0x1000);
        }
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,
                     CONCAT31((int3)((uint)extraout_EDX >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        break;
      case '\x06':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_ATK_E5_0048bbc0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        switch(uVar3) {
        case 0:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
          break;
        case 1:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0041ee53(0x40,0x100,(int)local_124,(int)local_134);
          break;
        case 2:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
          break;
        case 3:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
        }
        FUN_0047467a(&DAT_004b69b0,7,1);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 4) {
          FUN_0041e5db();
          if ((local_130 & 0xff) == 0) {
            FUN_004036f9(local_120,local_128);
            pcVar10 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
            FUN_004519e6((int)(local_13c + -8),iVar7 + 0x30,0x40,0x40,pcVar10);
          }
          uVar9 = 0;
          pbVar11 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
          uVar9 = FUN_00451913(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,pbVar11,uVar9);
          FUN_0045137c(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,
                       CONCAT31((int3)((uint)uVar9 >> 8),(undefined1)local_12c),
                       local_134 + (local_130 & 0xff) * 0x400);
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,1);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
        break;
      case '\a':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_ATK_E5_0048bbc0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        switch(uVar3) {
        case 0:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
          break;
        case 1:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0041ee53(0x40,0x100,(int)local_124,(int)local_134);
          break;
        case 2:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
          break;
        case 3:
          local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xe900,0,4);
          FUN_0047fcfd(local_124,local_134,0x4000);
        }
        local_138 = local_138 & 0xffffff00;
        while ((local_138 & 0xff) < 2) {
          FUN_0047467a(&DAT_004b69b0,7,1);
          local_130 = local_130 & 0xffffff00;
          while ((local_130 & 0xff) < 4) {
            FUN_0041e5db();
            if (((local_138 & 0xff) == 0) && ((local_130 & 0xff) == 0)) {
              FUN_004036f9(local_120,local_128);
              pcVar10 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
              FUN_004519e6((int)(local_13c + -8),iVar7 + 0x30,0x40,0x40,pcVar10);
            }
            uVar9 = 0;
            pbVar11 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
            FUN_00451913(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,pbVar11,uVar9);
            FUN_0045137c(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,
                         CONCAT31((int3)((uint)extraout_ECX_00 >> 8),(undefined1)local_12c),
                         local_134 + (local_130 & 0xff) * 0x400);
            FUN_0041e5f6();
            FUN_00403340(&DAT_004b1b18,2);
            FUN_0042c4e0();
            local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
          }
          local_138 = CONCAT31(local_138._1_3_,(char)local_138 + '\x01');
        }
        FUN_0041e5db();
        uVar9 = 0;
        pbVar11 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
        FUN_00451913(local_13c + -8,(HGLOBAL)(iVar7 + 0x30),0x40,0x40,pbVar11,uVar9);
        FUN_0043fcc9((int)local_14);
        FUN_0041e5f6();
        break;
      case '\b':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_MOV_E5_0048bbe0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
        FUN_0041ee53(0x30,0x60,(int)local_124,(int)local_134);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
        FUN_0047fcfd(local_124,local_134 + 0x480,0x1200);
        FUN_0047467a(&DAT_004b69b0,6,1);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 8) {
          FUN_0041e5db();
          FUN_004036f9(local_120,local_128);
          FUN_0045137c(local_13c,pvVar8,0x30,0x30,local_12c & 0xff,
                       (undefined4 *)
                       ((int)local_134 +
                       (-(uint)((int)(local_130 & 0xff) >> 2 != 0) & 0x1200) +
                       (-(uint)((local_130 & 1) != 0) & 0x900)));
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,2);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x7b00,0,4);
        FUN_0047fcfd(local_124,local_134,0x1200);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0047fcfd(local_124,local_134 + 0x480,0x1200);
        FUN_0047467a(&DAT_004b69b0,6,1);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 8) {
          FUN_0041e5db();
          FUN_004036f9(local_120,local_128);
          FUN_0045137c(local_13c,pvVar8,0x30,0x30,local_12c & 0xff,
                       (undefined4 *)
                       ((int)local_134 +
                       (-(uint)((int)(local_130 & 0xff) >> 2 != 0) & 0x1200) +
                       (-(uint)((local_130 & 1) != 0) & 0x900)));
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,2);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
        break;
      case '\t':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_MOV_E5_0048bbe0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xba00,0,4);
        FUN_0047fcfd(local_124,local_134,0x1200);
        FUN_0047467a(&DAT_004b69b0,8,1);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 6) {
          FUN_0041e5db();
          FUN_004036f9(local_120,local_128);
          FUN_0045137c(local_13c,pvVar8,0x30,0x30,local_12c & 0xff,
                       (undefined4 *)((int)local_134 + (-(uint)((local_130 & 1) != 0) & 0x900)));
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,8);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
        break;
      case '\n':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_SPC_E5_0048bbd0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8400,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        FUN_0047467a(&DAT_004b69b0,8,1);
        FUN_0041e5db();
        FUN_004036f9(local_120,local_128);
        FUN_0043eb1f(local_13c,pvVar8,local_12c & 0xff);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,2);
        FUN_0042c4e0();
        FUN_0041e5db();
        FUN_004036f9(local_120,local_128);
        FUN_0045137c(local_13c,(HGLOBAL)(iVar7 + 0x34),0x30,0x30,
                     CONCAT31((int3)((uint)extraout_ECX_01 >> 8),(undefined1)local_12c),local_134);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,3);
        FUN_0042c4e0();
        FUN_0041e5db();
        uVar13 = 3;
        uVar5 = 3;
        iVar7 = FUN_0047fa9e(local_128,1);
        bVar4 = (byte)iVar7;
        iVar7 = FUN_0047fa9e(local_120,1);
        FUN_0045218f(&DAT_004b4250,(byte)iVar7,bVar4,uVar5,uVar13);
        FUN_0043eb1f(local_13c,pvVar8,local_12c & 0xff);
        FUN_0041e5f6();
        break;
      case '\v':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_MOV_E5_0048bbe0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x9f00,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x2000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa800,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
        FUN_0041ee53(0x30,0x30,(int)local_124,(int)local_134);
        FUN_0041fb35(local_11c,(uint *)s_UNIT_SPC_E5_0048bbd0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 9) {
          FUN_0041e5db();
          FUN_004036f9(local_120,local_128);
          iVar7 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          FUN_0045137c(local_13c,pvVar8,0x30,0x30,local_12c & 0xff,
                       (undefined4 *)(iVar7 + (local_130 & 3) * 0x1000));
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,2);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
        FUN_0041e5db();
        FUN_004036f9(local_120,local_128);
        puVar12 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        FUN_0045137c(local_13c,pvVar8,0x30,0x30,
                     CONCAT31((int3)((uint)extraout_ECX_02 >> 8),(undefined1)local_12c),puVar12);
        FUN_0041e5f6();
        break;
      case '\f':
        FUN_0041fb35(local_11c,(uint *)s_UNIT_MOV_E5_0048bbe0);
        puVar6 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
        FUN_0041fc89(local_11c,local_18 & 0xff,puVar6);
        FUN_004192c5(local_11c);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x9f00,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x2000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xa800,0,4);
        FUN_0047fcfd(local_124,local_134,0x900);
        local_134 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
        local_124 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0xb100,0,4);
        FUN_0041ee53(0x30,0x30,(int)local_124,(int)local_134);
        local_130 = local_130 & 0xffffff00;
        while ((local_130 & 0xff) < 5) {
          FUN_0041e5db();
          FUN_004036f9(local_120,local_128);
          iVar7 = FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          FUN_0045137c(local_13c,pvVar8,0x30,0x30,local_12c & 0xff,
                       (undefined4 *)(iVar7 + (local_130 & 3) * 0x1000));
          FUN_0041e5f6();
          FUN_00403340(&DAT_004b1b18,2);
          FUN_0042c4e0();
          local_130 = CONCAT31(local_130._1_3_,(char)local_130 + '\x01');
        }
      }
      if (((param_4 != 0) && (param_2 != '\0')) && (param_2 != '\v')) {
        FUN_00403340(&DAT_004b1b18,8);
        FUN_0042c4e0();
      }
    }
    local_8 = 0xffffffff;
    FUN_004032d0(local_11c);
  }
  else {
    local_8 = 0xffffffff;
    FUN_004032d0(local_11c);
  }
  ExceptionList = local_10;
  return;
}

