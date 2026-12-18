/* Ghidra pseudocode, not original source. Address: 004570ee */

undefined4 FUN_004570ee(int param_1)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  int iVar4;
  undefined1 *puVar5;
  undefined4 *puVar6;
  undefined3 extraout_var;
  undefined2 extraout_var_00;
  undefined8 uVar7;
  uint uVar8;
  byte *local_38;
  HGLOBAL local_34;
  uint local_28;
  undefined4 *local_24;
  undefined2 local_20;
  int *local_1c;
  int *local_18;
  uint local_14;
  undefined4 local_10;
  int *local_c;
  uint local_8;
  
  local_10 = 0xffffffff;
  local_1c = (int *)FUN_00456079(param_1);
  local_8 = CONCAT31(local_8._1_3_,0xff);
  if (local_1c != (int *)0xffffffff) {
    cVar1 = FUN_00418c90((int)local_1c);
    if (cVar1 == '\x01') {
      for (local_14 = 0; local_14 < 0x73; local_14 = local_14 + 1) {
        local_18 = (int *)FUN_00418dd0(&DAT_00492f90,local_14);
        local_c = local_18;
        if (*local_18 == param_1) {
          local_8 = CONCAT31(local_8._1_3_,(undefined1)local_14);
          break;
        }
      }
      if ((local_8 & 0xff) == 0xff) {
        local_10 = 0xffffffff;
      }
      else {
        local_20 = (undefined2)local_c[1];
        iVar4 = FUN_004573c1(local_1c);
        if (iVar4 == 0) {
          FUN_00442b03(local_1c,(byte)local_20,local_20._1_1_,local_c[2] & 8,0);
          puVar5 = (undefined1 *)FUN_00403360((int)local_1c);
          FUN_004065a0(&local_20,puVar5);
          FUN_0045503f(&DAT_004b4250,(byte)local_20,local_20._1_1_);
          FUN_0047467a(&DAT_004b69b0,0xf,1);
          FUN_0045503f(&DAT_004b4250,(byte)local_20,local_20._1_1_);
          FUN_0043fcc9((int)local_1c);
        }
        else {
          FUN_0045503f(&DAT_004b4250,(byte)local_20,local_20._1_1_);
          FUN_0041e5db();
          FUN_00442b03(local_1c,(byte)local_20,local_20._1_1_,local_c[2] & 8,0);
          puVar5 = (undefined1 *)FUN_00403360((int)local_1c);
          FUN_004065a0(&local_20,puVar5);
          uVar7 = FUN_0044fa7e(CONCAT22(extraout_var_00,local_20));
          local_38 = (byte *)uVar7;
          local_34 = (HGLOBAL)((ulonglong)uVar7 >> 0x20);
          FUN_0044fa1f((undefined2 *)&local_28,CONCAT22((short)((ulonglong)uVar7 >> 0x30),local_20))
          ;
          bVar2 = FUN_0041c2b0((int)local_1c);
          local_24 = (undefined4 *)FUN_0043e572((uint)bVar2);
          FUN_0047467a(&DAT_004b69b0,0x2a,1);
          for (local_14 = 4; local_14 < 0x31; local_14 = local_14 + 4) {
            uVar3 = 0;
            uVar8 = 0x900;
            puVar6 = (undefined4 *)FUN_0040e090(&DAT_004ae4c8);
            FUN_0047fd13(puVar6,uVar8,uVar3);
            uVar8 = local_14 * 0x30;
            puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,(0x30 - local_14) * 0x30,0,4);
            FUN_0047fcfd(local_24,puVar6,uVar8);
            FUN_0041e5db();
            FUN_004036f9(local_28 & 0xff,local_28 >> 8 & 0xff);
            puVar6 = (undefined4 *)FUN_0047fa40(&DAT_004ae4c8,0,0,4);
            uVar3 = FUN_0041c2b0((int)local_1c);
            FUN_0045137c(local_38,local_34,0x30,0x30,CONCAT31(extraout_var,uVar3),puVar6);
            FUN_0041e5f6();
            if (local_14 == 4) {
              FUN_0041e5f6();
            }
            FUN_00403340(&DAT_004b1b18,1);
            FUN_0042c4e0();
          }
        }
        FUN_0044a88a(0x4b3d08);
        FUN_00403340(&DAT_004b1b18,4);
        FUN_0042c4e0();
        local_10 = 1;
      }
    }
    else {
      local_10 = 0xffffffff;
    }
  }
  return local_10;
}

