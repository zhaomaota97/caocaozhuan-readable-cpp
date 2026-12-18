/* Ghidra pseudocode, not original source. Address: 004591a1 */

int FUN_004591a1(uint param_1,byte param_2,byte param_3,undefined1 param_4)

{
  undefined2 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  uint uVar5;
  int iVar6;
  undefined2 *puVar7;
  undefined4 *puVar8;
  undefined3 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  undefined8 uVar9;
  byte *local_3c;
  HGLOBAL local_38;
  uint local_28;
  uint local_24;
  undefined4 *local_20;
  uint local_1c;
  int *local_18;
  uint *local_14;
  int local_10;
  uint *local_c;
  uint local_8;
  
  local_10 = -1;
  local_8 = CONCAT31(local_8._1_3_,0xff);
  if (param_1 < 0x200) {
    local_18 = (int *)FUN_00456079(param_1);
    if (local_18 != (int *)0xffffffff) {
      cVar2 = FUN_00418c90((int)local_18);
      if (cVar2 == '\x03') {
        for (local_1c = 0; local_1c < 0x73; local_1c = local_1c + 1) {
          local_14 = (uint *)FUN_00418dd0(&DAT_00492f90,local_1c);
          local_c = local_14;
          if (*local_14 == param_1) {
            local_8 = CONCAT31(local_8._1_3_,(undefined1)local_1c);
            break;
          }
        }
        if ((local_8 & 0xff) == 0xff) {
          local_10 = -1;
        }
        else {
          local_c[2] = local_c[2] & 0xffffff83;
          uVar5 = FUN_00449b27(param_4);
          local_c[2] = local_c[2] | uVar5;
          iVar6 = FUN_004573c1(local_18);
          if (iVar6 == 0) {
            FUN_0044274c(local_18,param_1,local_c[2],param_2,param_3);
            FUN_0047467a(&DAT_004b69b0,0xf,1);
            FUN_0045503f(&DAT_004b4250,param_2,param_3);
            FUN_0043fcc9((int)local_18);
          }
          else {
            FUN_0045503f(&DAT_004b4250,param_2,param_3);
            FUN_0041e5db();
            FUN_0044274c(local_18,param_1,local_c[2],param_2,param_3);
            puVar7 = (undefined2 *)FUN_00403360((int)local_18);
            uVar1 = *puVar7;
            uVar9 = FUN_0044fa7e(CONCAT22(extraout_var_00,uVar1));
            local_3c = (byte *)uVar9;
            local_38 = (HGLOBAL)((ulonglong)uVar9 >> 0x20);
            FUN_0044fa1f((undefined2 *)&local_28,CONCAT22(extraout_var_01,uVar1));
            bVar3 = FUN_0041c2b0((int)local_18);
            local_20 = (undefined4 *)FUN_0043e572((uint)bVar3);
            FUN_0047467a(&DAT_004b69b0,0x2a,1);
            for (local_24 = 4; local_24 < 0x31; local_24 = local_24 + 4) {
              uVar4 = 0;
              uVar5 = 0x900;
              puVar8 = (undefined4 *)FUN_0040e090(&DAT_004ae4c8);
              FUN_0047fd13(puVar8,uVar5,uVar4);
              uVar5 = local_24 * 0x30;
              puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,(0x30 - local_24) * 0x30,0,4);
              FUN_0047fcfd(local_20,puVar8,uVar5);
              FUN_0041e5db();
              FUN_004036f9(local_28 & 0xff,local_28 >> 8 & 0xff);
              puVar8 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
              uVar4 = FUN_0041c2b0((int)local_18);
              FUN_0045137c(local_3c,local_38,0x30,0x30,CONCAT31(extraout_var,uVar4),puVar8);
              FUN_0041e5f6();
              if (local_24 == 4) {
                FUN_0041e5f6();
              }
              FUN_00403340(&DAT_004b1b18,1);
              FUN_0042c4e0();
            }
          }
          FUN_0044a88a(0x4b3d08);
          local_10 = 1;
        }
      }
      else {
        local_10 = 1;
      }
    }
    if (local_10 == 1) {
      uVar5 = FUN_0045f670(local_18);
      FUN_00479a01(uVar5);
    }
  }
  else {
    local_10 = -1;
  }
  return local_10;
}

