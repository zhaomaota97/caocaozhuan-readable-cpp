/* Ghidra pseudocode, not original source. Address: 004044e9 */

void FUN_004044e9(void)

{
  ushort uVar1;
  ushort uVar2;
  ushort *puVar3;
  int iVar4;
  undefined4 *puVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  char *pcVar9;
  byte *pbVar10;
  byte bVar11;
  byte *this;
  byte *pbVar12;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 extraout_ECX_04;
  byte *pbVar13;
  int iVar14;
  HGLOBAL pvVar15;
  undefined3 uVar16;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  undefined4 extraout_EDX_04;
  undefined4 extraout_EDX_05;
  int iVar17;
  int iVar18;
  int iVar19;
  int iVar20;
  byte bStackY_1023;
  byte bStackY_101b;
  uint local_1014;
  byte local_1004 [4064];
  undefined4 uStackY_24;
  int iVar21;
  int iVar22;
  undefined4 uVar23;
  
  FUN_00481160();
  puVar3 = (ushort *)FUN_00403360(*(int *)(this + 0xc));
  uVar1 = *puVar3;
  bStackY_101b = (byte)(uVar1 >> 8);
  puVar3 = (ushort *)FUN_00403360((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
  uVar2 = *puVar3;
  bStackY_1023 = (byte)(uVar2 >> 8);
  iVar4 = FUN_00451a93(0x4b4250);
  iVar17 = (uVar1 & 0xff) - iVar4 / 0x30;
  iVar4 = FUN_00451aa4(0x4b4250);
  iVar18 = (uint)bStackY_101b - iVar4 / 0x30;
  iVar4 = FUN_00451a93(0x4b4250);
  iVar19 = (uVar2 & 0xff) - iVar4 / 0x30;
  iVar4 = FUN_00451aa4(0x4b4250);
  iVar20 = (uint)bStackY_1023 - iVar4 / 0x30;
  pbVar13 = (byte *)(iVar17 * 0x30);
  iVar4 = iVar18 * 0x30;
  pbVar12 = (byte *)(iVar19 * 0x30);
  iVar14 = iVar20 * 0x30;
  pvVar15 = (HGLOBAL)(iVar14 + 0x38);
  for (local_1014 = 0; local_1014 < 0x1b; local_1014 = local_1014 + 1) {
    uVar16 = (undefined3)((uint)this >> 8);
    switch(local_1014) {
    case 0:
      FUN_0041e5db();
      FUN_004036f9(iVar17,iVar18);
      FUN_004036f9(iVar19,iVar20);
      pcVar9 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      FUN_004519e6((int)(pbVar13 + -8),iVar4 + 0x30,0x40,0x40,pcVar9);
      pcVar9 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      FUN_004519e6((int)(pbVar12 + -8),iVar14 + 0x30,0x40,0x40,pcVar9);
      FUN_00406730(0x4b3d08);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x404740;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x404776;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      iVar22 = 4;
      iVar21 = 0;
      bVar11 = *this;
      iVar8 = FUN_0043e515((uint)*this);
      puVar5 = (undefined4 *)
               FUN_0047fa40(&DAT_004aab80,(uint)bVar11 * 0x6300 + (iVar8 + 6) * 0x900,iVar21,iVar22)
      ;
      uStackY_24 = 0x4047fb;
      FUN_0045137c(pbVar13,(HGLOBAL)(iVar4 + 0x38),0x30,0x30,
                   CONCAT31((int3)((uint)extraout_ECX >> 8),*this),puVar5);
      FUN_0041e5f6();
      break;
    case 2:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x404840;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x404876;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      uStackY_24 = 0x4048d2;
      FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                   CONCAT31((int3)((uint)extraout_ECX_00 >> 8),*this),puVar5);
      FUN_0041e5f6();
      iVar8 = FUN_004400e1(*(int **)(this + 0xc));
      if (iVar8 == 0) {
        iVar8 = FUN_004400a2(*(int **)(this + 0xc));
        if (iVar8 == 0) {
          FUN_0047467a(&DAT_004b69b0,0x20,1);
        }
        else {
          FUN_0047467a(&DAT_004b69b0,0x25,1);
        }
      }
      else {
        FUN_0047467a(&DAT_004b69b0,0x22,1);
      }
      break;
    case 8:
      FUN_0041e5db();
      FUN_00406730(0x4b3d08);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x404973;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x4049a9;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      iVar8 = FUN_004400a2(*(int **)(this + 0xc));
      if (iVar8 == 0) {
        if (*(int *)(this + 0x604) == 0) {
          puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          uStackY_24 = 0x404caf;
          FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                       CONCAT31((int3)((uint)extraout_EDX_00 >> 8),*this),puVar5);
        }
        else {
          uVar7 = 0x1000;
          pbVar10 = local_1004;
          puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
          FUN_0047fcfd(puVar5,(undefined4 *)pbVar10,uVar7);
          uStackY_24 = 0x404bc1;
          FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                       CONCAT31((int3)((uint)extraout_EDX >> 8),*this),(undefined4 *)local_1004);
          FUN_0041e5f6();
          FUN_0047467a(&DAT_004b69b0,0x21,1);
          for (bVar11 = 0; bVar11 < 6; bVar11 = bVar11 + 1) {
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
            FUN_0041e5db();
            FUN_004303c0(local_1004,0x40,0x40,bVar11 / 2 + 1);
            uStackY_24 = 0x404c69;
            FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                         CONCAT31((int3)((uint)extraout_ECX_03 >> 8),*this),(undefined4 *)local_1004
                        );
            FUN_0041e5f6();
          }
        }
        FUN_0041e5f6();
      }
      else {
        if (*(int *)(this + 0x604) == 0) {
          puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
          uStackY_24 = 0x404b3e;
          FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                       CONCAT31((int3)((uint)extraout_ECX_02 >> 8),*this),puVar5);
        }
        else {
          uVar7 = 0x1000;
          pbVar10 = local_1004;
          puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
          FUN_0047fcfd(puVar5,(undefined4 *)pbVar10,uVar7);
          uStackY_24 = 0x404a4c;
          FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                       CONCAT31((int3)((uint)extraout_ECX_01 >> 8),*this),(undefined4 *)local_1004);
          FUN_0041e5f6();
          FUN_0047467a(&DAT_004b69b0,0x21,1);
          for (bVar11 = 0; bVar11 < 6; bVar11 = bVar11 + 1) {
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
            FUN_0041e5db();
            uVar23 = FUN_004303c0(local_1004,0x40,0x40,bVar11 / 2 + 1);
            uStackY_24 = 0x404af5;
            FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                         CONCAT31((int3)((uint)uVar23 >> 8),*this),(undefined4 *)local_1004);
            FUN_0041e5f6();
          }
        }
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,8);
        FUN_0042c4e0();
      }
      break;
    case 0xc:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x404cf4;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x404d2a;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x1000,0,4);
      uStackY_24 = 0x404d89;
      FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                   CONCAT31((int3)((uint)extraout_EDX_01 >> 8),*this),puVar5);
      FUN_0041e5f6();
      break;
    case 0xd:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x404dce;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x404e04;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      if (iVar8 == 0) {
        FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
        FUN_0047467a(&DAT_004b69b0,7,1);
      }
      else if ((*(int *)(this + 0x84) == 0) && (*(int *)(this + 0x254) == 0)) {
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        uStackY_24 = 0x404ecc;
        FUN_0045137c(pbVar12 + *(int *)(this + 0x60c),
                     (HGLOBAL)((int)pvVar15 + *(int *)(this + 0x610)),0x30,0x30,
                     CONCAT31((int3)((uint)puVar5 >> 8),this[1]),puVar5);
        FUN_00435829(this[1],*this);
        FUN_0047467a(&DAT_004b69b0,(*(int *)(this + 0x604) != 0) + 0x1e,1);
      }
      else {
        uVar7 = 0x900;
        pbVar10 = local_1004;
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        FUN_0047fcfd(puVar5,(undefined4 *)pbVar10,uVar7);
        uVar23 = FUN_004303c0(local_1004,0x30,0x30,0xc);
        uStackY_24 = 0x404f8e;
        FUN_0045137c(pbVar12 + *(int *)(this + 0x60c),
                     (HGLOBAL)((int)pvVar15 + *(int *)(this + 0x610)),0x30,0x30,
                     CONCAT31((int3)((uint)uVar23 >> 8),this[1]),(undefined4 *)local_1004);
        FUN_0047467a(&DAT_004b69b0,(*(int *)(this + 0x604) != 0) + 0x23,1);
      }
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x2000,0,4);
      uStackY_24 = 0x404fed;
      FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                   CONCAT31((int3)((uint)extraout_EDX_02 >> 8),*this),puVar5);
      FUN_0041e5f6();
      break;
    case 0xe:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x405032;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x405068;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      if (iVar8 == 0) {
        FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      }
      else if ((*(int *)(this + 0x84) == 0) && (*(int *)(this + 0x254) == 0)) {
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        uStackY_24 = 0x40511a;
        FUN_0045137c(pbVar12 + *(int *)(this + 0x60c),
                     (HGLOBAL)((int)pvVar15 + *(int *)(this + 0x610)),0x30,0x30,
                     CONCAT31((int3)((uint)puVar5 >> 8),this[1]),puVar5);
        FUN_00435829(this[1],*this);
      }
      else {
        uVar7 = 0x900;
        pbVar10 = local_1004;
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        FUN_0047fcfd(puVar5,(undefined4 *)pbVar10,uVar7);
        uVar23 = FUN_004303c0(local_1004,0x30,0x30,0xc);
        if (*(int *)(this + 0x604) != 0) {
          uStackY_24 = 0x40519f;
          uVar23 = FUN_0043053e(local_1004,0x30,0x30,0xf,0xf,4);
        }
        uStackY_24 = 0x4051e2;
        FUN_0045137c(pbVar12 + *(int *)(this + 0x60c),
                     (HGLOBAL)((int)pvVar15 + *(int *)(this + 0x610)),0x30,0x30,
                     CONCAT31((int3)((uint)uVar23 >> 8),this[1]),(undefined4 *)local_1004);
      }
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
      uStackY_24 = 0x40521f;
      FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                   CONCAT31((int3)((uint)puVar5 >> 8),*this),puVar5);
      FUN_0041e5f6();
      break;
    case 0xf:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x405264;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x40529a;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      if (iVar8 == 0) {
        FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      }
      else {
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        uStackY_24 = 0x405315;
        FUN_0045137c(pbVar12,pvVar15,0x30,0x30,CONCAT31((int3)((uint)extraout_EDX_03 >> 8),this[1]),
                     puVar5);
      }
      puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
      uStackY_24 = 0x405352;
      FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                   CONCAT31((int3)((uint)puVar5 >> 8),*this),puVar5);
      FUN_0041e5f6();
      break;
    case 0x11:
      FUN_0041e5db();
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x405397;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x4053cd;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      iVar8 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      if (iVar8 == 0) {
        FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
        uStackY_24 = 0x40544b;
        FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                     CONCAT31((int3)((uint)extraout_EDX_04 >> 8),*this),puVar5);
      }
      else {
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x4000,0,4);
        uStackY_24 = 0x405488;
        FUN_0045137c(pbVar12,pvVar15,0x30,0x30,CONCAT31((int3)((uint)puVar5 >> 8),this[1]),puVar5);
        puVar5 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x3000,0,4);
        uStackY_24 = 0x4054c5;
        FUN_0045137c(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,
                     CONCAT31((int3)((uint)extraout_ECX_04 >> 8),*this),puVar5);
        if (*(int *)(this + 0x84) == 0) {
          if (*(int *)(this + 0x254) != 0) {
            FUN_0044faf1(CONCAT31(uVar16,this[1]),*(uint *)(this + 0x254),0x45,0x18);
          }
        }
        else {
          FUN_0044faf1(CONCAT31(uVar16,this[1]),*(uint *)(this + 0x84),0x12,0x18);
        }
      }
      FUN_0041e5f6();
      FUN_00404186(this,local_1014);
      break;
    case 0x19:
      uVar7 = *(uint *)(this + 0x84);
      uVar6 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      uVar7 = FUN_0047fa9e(uVar6,uVar7);
      iVar8 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)this[1] * 0x24));
      uVar6 = FUN_0040721b(&DAT_004a1b68 + iVar8 * 0x48,extraout_EDX_05);
      if (uVar7 < uVar6 / 5) {
        FUN_00442718(&DAT_004b2c50 + (uint)this[1] * 0x24,0x20);
      }
      FUN_0041e5db();
      FUN_004036f9(iVar19,iVar20);
      pcVar9 = (char *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      FUN_004519e6((int)(pbVar12 + -8),iVar14 + 0x30,0x40,0x40,pcVar9);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x5900,0,4);
      uStackY_24 = 0x405654;
      FUN_00451913(pbVar12 + -8,(HGLOBAL)(iVar14 + 0x30),0x40,0x40,pbVar10,uVar23);
      uVar23 = 0;
      pbVar10 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0x4900,0,4);
      uStackY_24 = 0x40568a;
      FUN_00451913(pbVar13 + -8,(HGLOBAL)(iVar4 + 0x30),0x40,0x40,pbVar10,uVar23);
      FUN_0043eb1f(pbVar12,pvVar15,(uint)this[1]);
      FUN_0043eb1f(pbVar13,(HGLOBAL)(iVar4 + 0x38),(uint)*this);
      FUN_0041e5f6();
      FUN_00404186(this,local_1014);
    }
    FUN_00403340(&DAT_004b1b18,1);
    FUN_0042c4e0();
  }
  return;
}

