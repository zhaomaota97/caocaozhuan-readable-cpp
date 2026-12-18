/* Ghidra pseudocode, not original source. Address: 0041d4db */

void __fastcall FUN_0041d4db(byte *param_1)

{
  byte bVar1;
  ushort uVar2;
  int iVar3;
  uint uVar4;
  undefined2 extraout_var;
  undefined1 *puVar5;
  undefined4 *puVar6;
  undefined4 *puVar7;
  undefined2 *puVar8;
  byte *pbVar9;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined2 extraout_var_00;
  undefined8 uVar10;
  char cVar11;
  int iVar12;
  byte *local_138;
  HGLOBAL local_134;
  uint local_130;
  byte *local_12c;
  HGLOBAL local_128;
  uint local_124;
  uint local_120;
  uint local_11c;
  uint local_118;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485252;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  bVar1 = FUN_0045533d(&DAT_004b4250,param_1[2],param_1[0x18],'\x04',*param_1);
  param_1[3] = bVar1;
  if (param_1[3] == 0xff) {
    local_8 = 0xffffffff;
    FUN_004032d0(local_114);
  }
  else {
    *(undefined **)(param_1 + 8) = &DAT_004b2c50 + (uint)param_1[3] * 0x24;
    iVar3 = FUN_0045f670(*(undefined4 **)(param_1 + 8));
    *(undefined **)(param_1 + 0x10) = &DAT_004a1b68 + iVar3 * 0x48;
    iVar3 = FUN_0041c4e9(CONCAT31((int3)((uint)param_1 >> 8),*param_1),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),param_1[3]),0);
    if (iVar3 == 0) {
      local_8 = 0xffffffff;
      FUN_004032d0(local_114);
    }
    else {
      FUN_0041c762(param_1,-1);
      bVar1 = FUN_00406610(*(int *)(param_1 + 0x10));
      local_11c = CONCAT31(local_11c._1_3_,bVar1);
      uVar4 = FUN_004095a0(&DAT_004abfa0 + (uint)bVar1 * 0x1b,5);
      local_118 = CONCAT31(local_118._1_3_,(char)((uVar4 & 0xff) << 1));
      uVar4 = FUN_004095a0(&DAT_004abfa0 + (local_11c & 0xff) * 0x1b,6);
      local_120 = CONCAT31(local_120._1_3_,(char)((uVar4 & 0xff) << 1));
      FUN_00406e17(*(void **)(param_1 + 0x10),5,local_118 & 0xff);
      FUN_00406e17(*(void **)(param_1 + 0x10),6,local_120 & 0xff);
      uVar10 = FUN_0040721b(*(void **)(param_1 + 0x10),extraout_EDX);
      FUN_0043f6cd(*(int **)(param_1 + 8),(int)((ulonglong)uVar10 >> 0x20),(uint)uVar10);
      uVar10 = FUN_0040724a(*(void **)(param_1 + 0x10),param_1);
      FUN_0043f70e(*(int **)(param_1 + 8),(int)((ulonglong)uVar10 >> 0x20),(uint)uVar10);
      iVar12 = 0;
      iVar3 = 0;
      cVar11 = '\v';
      uVar2 = FUN_00409500(*(ushort **)(param_1 + 0x10));
      FUN_0045778f(CONCAT22(extraout_var,uVar2),cVar11,iVar3,iVar12);
      FUN_0041fb35(local_114,(uint *)s_UNIT_SPC_E5_0048bbd0);
      puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      uVar4 = FUN_0043fc48(*(int **)(param_1 + 8));
      FUN_0041fc89(local_114,uVar4 & 0xff,puVar5);
      uVar4 = 0x900;
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
      puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
      FUN_0047fcfd(puVar7,puVar6,uVar4);
      FUN_0040dff0(*(void **)(param_1 + 0x10),(char)local_11c + '\x01');
      puVar5 = (undefined1 *)FUN_0047fa40(&DAT_004ae4c8,0x6900,0,4);
      uVar4 = FUN_0043fc48(*(int **)(param_1 + 8));
      FUN_0041fc89(local_114,uVar4 & 0xff,puVar5);
      uVar4 = 0x900;
      puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
      puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x8d00,0,4);
      FUN_0047fcfd(puVar7,puVar6,uVar4);
      FUN_004192c5(local_114);
      puVar8 = (undefined2 *)FUN_00403360(*(int *)(param_1 + 8));
      uVar10 = FUN_0044fa7e(CONCAT22(extraout_var_00,*puVar8));
      local_138 = (byte *)uVar10;
      local_12c = local_138;
      local_134 = (HGLOBAL)((ulonglong)uVar10 >> 0x20);
      local_128 = local_134;
      puVar8 = (undefined2 *)FUN_00403360(*(int *)(param_1 + 8));
      FUN_0044fa1f((undefined2 *)&local_130,CONCAT22((short)((uint)puVar8 >> 0x10),*puVar8));
      FUN_0047467a(&DAT_004b69b0,0x21,1);
      for (local_124 = 0; local_124 < 0x10; local_124 = local_124 + 1) {
        FUN_0041e5db();
        FUN_004036f9(local_130 & 0xff,local_130 >> 8 & 0xff);
        bVar1 = (char)(local_124 >> 1) + 1;
        iVar12 = 0x30;
        iVar3 = 0x30;
        pbVar9 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_004303c0(pbVar9,iVar3,iVar12,bVar1);
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_0045137c(local_12c,local_128,0x30,0x30,
                     CONCAT31((int3)((uint)extraout_ECX_00 >> 8),param_1[3]),puVar6);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
      FUN_0047467a(&DAT_004b69b0,0xc,1);
      for (local_124 = 0; local_124 < 0x10; local_124 = local_124 + 1) {
        uVar4 = 0x900;
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        puVar7 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0x900,0,4);
        FUN_0047fcfd(puVar7,puVar6,uVar4);
        FUN_0041e5db();
        FUN_004036f9(local_130 & 0xff,local_130 >> 8 & 0xff);
        bVar1 = (byte)(0x10 - local_124 >> 1);
        iVar12 = 0x30;
        iVar3 = 0x30;
        pbVar9 = (byte *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_004303c0(pbVar9,iVar3,iVar12,bVar1);
        puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
        FUN_0045137c(local_12c,local_128,0x30,0x30,CONCAT31((int3)((uint)puVar6 >> 8),param_1[3]),
                     puVar6);
        FUN_0041e5f6();
        FUN_00403340(&DAT_004b1b18,1);
        FUN_0042c4e0();
      }
      FUN_0041df70(*(int **)(param_1 + 8));
      FUN_00407757(*(int *)(param_1 + 0x10));
      FUN_0042f699(2);
      for (local_124 = 0; local_124 < 0x44; local_124 = local_124 + 1) {
        uVar4 = FUN_0041df70(*(int **)(param_1 + 8));
        uVar4 = FUN_00409580(&DAT_004af4c0 + local_124 * 0x46,(uVar4 & 0xff) - 1);
        if ((uVar4 & 0xff) == 0) {
          uVar4 = FUN_0041df70(*(int **)(param_1 + 8));
          uVar4 = FUN_00409580(&DAT_004af4c0 + local_124 * 0x46,uVar4 & 0xff);
          if ((uVar4 & 0xff) != 0) {
            uVar4 = FUN_0041df70(*(int **)(param_1 + 8));
            uVar4 = FUN_00409580(&DAT_004af4c0 + local_124 * 0x46,uVar4 & 0xff);
            bVar1 = FUN_004065d0(*(int *)(param_1 + 0x10));
            if ((uVar4 & 0xff) <= (uint)bVar1) {
              FUN_0045f710(&DAT_004af4c0 + local_124 * 0x46);
              FUN_0042f699(2);
            }
          }
        }
      }
      FUN_0043fe2c(*(int **)(param_1 + 8));
      FUN_0043fcc9(*(int *)(param_1 + 8));
      local_8 = 0xffffffff;
      FUN_004032d0(local_114);
    }
  }
  ExceptionList = local_10;
  return;
}

