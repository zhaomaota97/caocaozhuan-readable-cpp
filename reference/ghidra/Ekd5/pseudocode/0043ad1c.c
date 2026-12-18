/* Ghidra pseudocode, not original source. Address: 0043ad1c */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __fastcall FUN_0043ad1c(uint *param_1)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  undefined3 extraout_var_02;
  undefined3 extraout_var_03;
  undefined1 *puVar5;
  undefined2 *puVar6;
  undefined3 extraout_var_04;
  undefined4 uVar7;
  undefined3 extraout_var_05;
  undefined3 extraout_var_06;
  undefined3 extraout_var_07;
  undefined3 extraout_var_08;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined2 local_14 [2];
  undefined4 local_10;
  byte local_c;
  byte local_8;
  undefined3 uStack_7;
  
  _local_8 = CONCAT31(uStack_7,0xff);
  bVar1 = FUN_00425af0(param_1,0x80);
  if (CONCAT31(extraout_var,bVar1) == 0) {
    local_c = FUN_0043f74f((int *)param_1);
  }
  else {
    local_c = 100;
  }
  FUN_0045f710(&local_10);
  DAT_004b2c38 = 0xff;
  _DAT_004b2c1c = 0;
  FUN_0045f650(&DAT_004b5df0,*param_1);
  if (((char)param_1[2] != -1) &&
     (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)(byte)param_1[2] * 0x24)), cVar2 != '\x02'))
  {
    *(undefined1 *)(param_1 + 2) = 0xff;
    FUN_00442669(param_1,1);
  }
  cVar2 = FUN_00418c90((int)param_1);
  if (((cVar2 == '\x02') && (bVar1 = FUN_00425af0(param_1,2), CONCAT31(extraout_var_00,bVar1) == 0))
     && (bVar3 = FUN_004066e0(param_1,8), CONCAT31(extraout_var_01,bVar3) == 0)) {
    FUN_0043a28a(param_1,extraout_EDX);
    if ((((DAT_004b2c24 & 1) == 0) ||
        (bVar1 = FUN_00425af0(param_1,0x80), CONCAT31(extraout_var_02,bVar1) != 0)) ||
       ((char)param_1[1] == '#')) {
      uVar4 = FUN_00425ad0((int)param_1);
      switch(uVar4) {
      case 0:
      case 4:
        if ((char)param_1[2] == -1) {
          FUN_004065a0(&local_10,(undefined1 *)((int)param_1 + 9));
        }
        else {
          puVar5 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)(byte)param_1[2] * 0x24));
          FUN_004065a0(&local_10,puVar5);
          cVar2 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)(byte)param_1[2] * 0x24));
          if ((cVar2 == '\0') ||
             (cVar2 = FUN_00425ad0((int)(&DAT_004b2c50 + (uint)(byte)param_1[2] * 0x24)),
             cVar2 == '\x04')) {
            puVar6 = FUN_0043b490(&DAT_004b2c50 + (uint)(byte)param_1[2] * 0x24,local_14);
            FUN_004065a0(&DAT_004b2c38,(undefined1 *)puVar6);
          }
        }
        bVar1 = FUN_00425af0(param_1,0x80);
        if (CONCAT31(extraout_var_04,bVar1) == 0) {
          bVar3 = FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                               CONCAT31((int3)((uint)extraout_EDX_00 >> 8),local_c),8,0xff,0xff,1);
          _local_8 = CONCAT31(uStack_7,bVar3);
          if (((char)param_1[2] == -1) || (bVar3 != (byte)param_1[2])) {
            FUN_00438178((byte *)&local_10,10,(byte)param_1[1]);
            bVar3 = FUN_00438308(param_1,(byte *)&local_10,0xff,2,*(undefined1 *)((int)param_1 + 6),
                                 *(undefined1 *)((int)param_1 + 7),1);
            if (bVar3 == 1) {
              puVar5 = FUN_00437e2e(param_1,(byte *)&local_10,(undefined1 *)((int)param_1 + 6),
                                    local_c,'\x01');
              FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                           CONCAT31((int3)((uint)puVar5 >> 8),local_c),4,0xff,0xff,1);
            }
            else {
              bVar3 = FUN_00438308(param_1,(byte *)&local_10,0xff,2,
                                   *(undefined1 *)((int)param_1 + 6),
                                   *(undefined1 *)((int)param_1 + 7),0);
              if (bVar3 == 0xff) {
                FUN_0043a7c9(param_1,local_c);
              }
              else {
                puVar5 = FUN_00437e2e(param_1,(byte *)&local_10,(undefined1 *)((int)param_1 + 6),
                                      local_c,'\x01');
                FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                             CONCAT31((int3)((uint)puVar5 >> 8),local_c),4,0xff,0xff,1);
              }
            }
          }
          else {
            uVar7 = FUN_00438178((byte *)&local_10,0x14,(byte)param_1[1]);
            FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                         CONCAT31((int3)((uint)uVar7 >> 8),local_c),4,0xff,0xff,1);
          }
        }
        else {
          bVar3 = FUN_00438308(param_1,(byte *)((int)param_1 + 6),0xff,2,(byte)local_10,
                               local_10._1_1_,1);
          if (bVar3 == 1) {
            FUN_004065a0(&DAT_004b2c20,(undefined1 *)&local_10);
          }
          else {
            bVar3 = FUN_00438308(param_1,(byte *)((int)param_1 + 6),0xff,2,(byte)local_10,
                                 local_10._1_1_,0);
            if (bVar3 == 0) {
              FUN_004065a0(&DAT_004b2c20,(undefined1 *)((int)param_1 + 6));
              FUN_004065a0((void *)((int)param_1 + 9),(undefined1 *)((int)param_1 + 6));
            }
            else {
              FUN_004065a0(&DAT_004b2c20,(undefined1 *)&local_10);
            }
          }
        }
        break;
      case 1:
        FUN_0043a7c9(param_1,local_c);
        break;
      case 2:
        FUN_00438308(param_1,(byte *)((int)param_1 + 6),0,4,0xff,0xff,1);
        FUN_004065a0(&DAT_004b2c20,(undefined1 *)((int)param_1 + 6));
        break;
      case 3:
        bVar3 = FUN_00438308(param_1,(byte *)((int)param_1 + 6),(uint)local_c,8,0xff,0xff,1);
        _local_8 = CONCAT31(uStack_7,bVar3);
        if (bVar3 == 0xff) {
          FUN_004065a0(&DAT_004b2c20,(undefined1 *)((int)param_1 + 6));
        }
        else {
          FUN_00438308(param_1,(byte *)((int)param_1 + 6),CONCAT31(extraout_var_05,local_c),4,0xff,
                       0xff,1);
        }
      }
    }
    else {
      bVar1 = FUN_00406710((int)param_1);
      if (CONCAT31(extraout_var_03,bVar1) == 0) {
        cVar2 = FUN_00418c90(0x4b313c);
        if (cVar2 == '\x02') {
          puVar5 = (undefined1 *)FUN_00403360(0x4b313c);
          FUN_004065a0(&local_10,puVar5);
        }
        else {
          local_10 = CONCAT31(local_10._1_3_,0xff);
        }
      }
      else {
        puVar5 = (undefined1 *)FUN_00403360(0x4b2c50);
        FUN_004065a0(&local_10,puVar5);
      }
      if ((local_10 & 0xff) == 0xff) {
        FUN_0043a7c9(param_1,local_c);
      }
      else {
        FUN_00438178((byte *)&local_10,10,(byte)param_1[1]);
        bVar3 = FUN_00438308(param_1,(byte *)&local_10,0xff,2,*(undefined1 *)((int)param_1 + 6),
                             *(undefined1 *)((int)param_1 + 7),1);
        if (bVar3 == 1) {
          FUN_00437e2e(param_1,(byte *)&local_10,(undefined1 *)((int)param_1 + 6),local_c,'\x01');
          FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                       CONCAT31((int3)((uint)extraout_ECX_00 >> 8),local_c),4,0xff,0xff,1);
        }
        else {
          bVar3 = FUN_00438308(param_1,(byte *)&local_10,0xff,2,*(undefined1 *)((int)param_1 + 6),
                               *(undefined1 *)((int)param_1 + 7),0);
          if (bVar3 == 0xff) {
            FUN_0043a7c9(param_1,local_c);
          }
          else {
            FUN_00437e2e(param_1,(byte *)&local_10,(undefined1 *)((int)param_1 + 6),local_c,'\x01');
            FUN_00438308(param_1,(byte *)((int)param_1 + 6),
                         CONCAT31((int3)((uint)extraout_ECX >> 8),local_c),4,0xff,0xff,1);
          }
        }
      }
    }
    FUN_0043a956(param_1);
    FUN_00440252(param_1);
    bVar1 = FUN_00425af0(param_1,0x80);
    if ((CONCAT31(extraout_var_06,bVar1) == 0) &&
       (cVar2 = FUN_00425ad0((int)param_1), cVar2 != '\x04')) {
      if (DAT_004b2c44 == 0xff) {
        FUN_0043aafb((int *)param_1);
      }
      else {
        FUN_00441488(param_1,'\x02',DAT_004b2c28,DAT_004b2c44);
        FUN_0043dc99(param_1,DAT_004b2c44);
        if (DAT_004b2c44 == 0x39) {
          _DAT_004b420c = 1;
        }
      }
    }
    bVar1 = FUN_00425af0(param_1,0x80);
    if ((CONCAT31(extraout_var_07,bVar1) == 0) &&
       (bVar1 = FUN_00425af0(param_1,4), CONCAT31(extraout_var_08,bVar1) != 0)) {
      FUN_00442718(param_1,2);
    }
  }
  return;
}

