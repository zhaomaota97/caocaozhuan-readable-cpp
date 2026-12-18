/* Ghidra pseudocode, not original source. Address: 00438308 */

byte __thiscall
FUN_00438308(void *this,byte *param_1,uint param_2,uint param_3,undefined1 param_4,
            undefined1 param_5,int param_6)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  char cVar4;
  int iVar5;
  undefined4 *puVar6;
  undefined3 extraout_var;
  uint uVar7;
  undefined1 *puVar8;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined *puVar9;
  byte *extraout_ECX;
  byte *extraout_ECX_00;
  byte *extraout_ECX_01;
  byte *pbVar10;
  byte *extraout_ECX_02;
  byte *extraout_ECX_03;
  byte *extraout_ECX_04;
  byte *extraout_ECX_05;
  byte *extraout_ECX_06;
  byte bVar11;
  undefined4 extraout_EDX;
  uint uVar12;
  byte *local_54;
  uint local_4c;
  uint local_48;
  uint local_44;
  char local_40;
  undefined1 local_3f;
  undefined1 local_3c;
  uint local_38;
  uint local_34;
  byte *local_30;
  byte *local_2c;
  uint local_28;
  uint local_24;
  byte *local_20;
  int local_1c;
  char local_18 [4];
  undefined1 local_14;
  int local_10;
  byte *local_c;
  uint local_8;
  
  iVar5 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
  puVar6 = (undefined4 *)(iVar5 + 0x12c0);
  FUN_0045f710(&local_40);
  FUN_0045f710(&local_4c);
  FUN_00418cd0(local_18,param_4,param_5);
  bVar1 = FUN_00406710((int)this);
  local_44 = CONCAT31(local_44._1_3_,bVar1);
  local_48 = CONCAT31(local_48._1_3_,0xff);
  local_8 = CONCAT31(local_8._1_3_,0xff);
  local_14 = 0xff;
  local_1c = 1;
  bVar1 = FUN_00425af0(this,0x80);
  local_10 = CONCAT31(extraout_var,bVar1);
  iVar5 = FUN_0043b420((char *)param_1,local_18);
  if (iVar5 == 0) {
    FUN_0047fd13(puVar6,(uint)DAT_004b422c * (uint)DAT_004b422d,0xff);
    iVar5 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
    *(undefined1 *)(iVar5 + 0x1900) = 0xff;
    *(undefined1 *)((int)puVar6 + (uint)param_1[1] * (uint)DAT_004b422c + (uint)*param_1) = 0;
    if ((param_3 & 4) != 0) {
      DAT_004b2c4c = 0;
      DAT_004b2c28 = 0xff;
      DAT_004b2c20 = 0xff;
      DAT_004b2c44 = 0xff;
      puVar9 = &DAT_004a1b68 + *(int *)this * 0x48;
      local_54 = &DAT_004ac7ac;
      for (bVar11 = 0; bVar11 < 0x44; bVar11 = bVar11 + 1) {
        bVar2 = FUN_00406610((int)puVar9);
        uVar7 = FUN_00409580(&DAT_004af4c0 + (uint)bVar11 * 0x46,(uint)bVar2);
        if ((uVar7 & 0xff) != 0) {
          bVar2 = FUN_00406610((int)puVar9);
          uVar7 = FUN_00409580(&DAT_004af4c0 + (uint)bVar11 * 0x46,(uint)bVar2);
          bVar2 = FUN_004065d0((int)puVar9);
          if (((uVar7 & 0xff) <= (uint)bVar2) &&
             (bVar2 = FUN_00425ad0((int)(&DAT_004af4c0 + (uint)bVar11 * 0x46)),
             (uint)bVar2 <= *(uint *)((int)this + 0x14))) {
            *local_54 = bVar11;
            local_54 = local_54 + 1;
          }
        }
      }
      *local_54 = 0xff;
      if (local_10 == 0) {
        FUN_0043a529(this,param_1);
      }
    }
    local_3c = FUN_00435991(param_1);
    uVar7 = FUN_0043f7cf(this,CONCAT31((int3)((uint)extraout_EDX >> 8),local_3c));
    if ((uVar7 & 0xff) != 0xff) {
      local_24 = local_24 & 0xffffff00;
      while ((local_1c != 0 && ((local_24 & 0xff) < (param_2 & 0xff)))) {
        local_1c = 0;
        local_48 = CONCAT31(local_48._1_3_,0xff);
        local_8 = CONCAT31(local_8._1_3_,0xff);
        for (local_34 = 0; local_34 < DAT_004b422d; local_34 = local_34 + 1) {
          for (local_28 = 0; local_28 < DAT_004b422c; local_28 = local_28 + 1) {
            bVar11 = *(byte *)((int)puVar6 + local_34 * DAT_004b422c + local_28);
            if ((((local_24 & 0xff) < (uint)bVar11) && (bVar11 != 0xff)) &&
               ((uint)bVar11 < (local_8 & 0xff))) {
              local_8 = CONCAT31(local_8._1_3_,bVar11);
            }
            if ((uint)bVar11 == (local_24 & 0xff)) {
              local_40 = (char)local_28;
              local_3f = (undefined1)local_34;
              iVar5 = FUN_0043b420((char *)param_1,&local_40);
              pbVar10 = extraout_ECX;
              if (((iVar5 != 0) || (param_6 == 0)) ||
                 (iVar5 = FUN_00437d59(this,&local_40), pbVar10 = extraout_ECX_00, iVar5 == 0)) {
                for (local_38 = 0; local_38 < 4; local_38 = local_38 + 1) {
                  puVar8 = FUN_004359f5(&local_40,
                                        CONCAT31((int3)((uint)pbVar10 >> 8),(undefined1)local_38));
                  FUN_004065a0(&local_4c,puVar8);
                  pbVar10 = extraout_ECX_01;
                  if ((local_4c & 0xff) != 0xff) {
                    local_20 = (byte *)((local_4c & 0xff) +
                                       (local_4c >> 8 & 0xff) * (uint)DAT_004b422c);
                    local_30 = (byte *)((int)puVar6 + (int)local_20);
                    iVar5 = FUN_0047fa40(&DAT_004aeb38,0,0,4);
                    local_2c = local_20 + iVar5 + 0xc80;
                    iVar5 = FUN_0047fa40(&DAT_004aab68,0,0,4);
                    local_c = local_20 + iVar5 + 0x640;
                    pbVar10 = (byte *)(uint)*local_30;
                    if (pbVar10 == (byte *)0xff) {
                      uVar3 = FUN_00435991((byte *)&local_4c);
                      uVar7 = FUN_0043f7cf(this,CONCAT31(extraout_var_00,uVar3));
                      pbVar10 = (byte *)(uVar7 & 0xff);
                      if (((pbVar10 != (byte *)0xff) &&
                          (pbVar10 = (byte *)(param_2 & 0xff),
                          (byte *)((uVar7 & 0xff) + (uint)bVar11) <= pbVar10)) &&
                         (((*local_2c == 0xff ||
                           (uVar12 = local_44 & 0xff,
                           bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (uint)*local_2c * 0x24)),
                           uVar12 == CONCAT31(extraout_var_01,bVar1))) ||
                          ((pbVar10 = extraout_ECX_02, param_6 == 0 && (local_10 != 0)))))) {
                        *local_30 = bVar11 + (char)uVar7;
                        local_1c = 1;
                        pbVar10 = local_30;
                        if ((uint)*local_30 < (local_48 & 0xff)) {
                          if ((param_6 == 0) || (local_10 != 0)) {
                            pbVar10 = (byte *)CONCAT31((int3)((uint)local_30 >> 8),*local_30);
                            local_48 = CONCAT31(local_48._1_3_,*local_30);
                          }
                          else {
                            iVar5 = FUN_00437d59(this,(undefined1 *)&local_4c);
                            pbVar10 = extraout_ECX_03;
                            if (iVar5 == 0) {
                              local_48 = CONCAT31(local_48._1_3_,*local_30);
                              pbVar10 = (byte *)(local_8 & 0xff);
                              if (pbVar10 < (byte *)(uint)*local_30) {
                                local_48 = CONCAT31(local_48._1_3_,(undefined1)local_8);
                              }
                            }
                          }
                        }
                        if (((param_3 & 8) != 0) &&
                           (iVar5 = FUN_0047fa40(&DAT_004aab68,0,0,4), pbVar10 = local_20,
                           local_20[iVar5] != 0xff)) {
                          iVar5 = FUN_0047fa40(&DAT_004aab68,0,0,4);
                          cVar4 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)local_20[iVar5] * 0x24));
                          pbVar10 = extraout_ECX_04;
                          if (cVar4 == '\x02') {
                            iVar5 = FUN_0047fa40(&DAT_004aab68,0,0,4);
                            return local_20[iVar5];
                          }
                        }
                        if (((param_3 & 2) != 0) &&
                           (iVar5 = FUN_0043b420((char *)&local_4c,local_18),
                           pbVar10 = extraout_ECX_05, iVar5 != 0)) {
                          return 1;
                        }
                        if ((param_3 & 4) != 0) {
                          FUN_0043a529(this,(byte *)&local_4c);
                          pbVar10 = extraout_ECX_06;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
          if (local_1c == 0) {
            if ((local_8 & 0xff) != 0xff) {
              local_48 = CONCAT31(local_48._1_3_,(undefined1)local_8);
              local_1c = 1;
            }
          }
          else if ((local_8 & 0xff) < (local_48 & 0xff)) {
            local_48 = CONCAT31(local_48._1_3_,(undefined1)local_8);
          }
        }
        local_24 = CONCAT31(local_24._1_3_,(undefined1)local_48);
      }
    }
  }
  return 0xff;
}

