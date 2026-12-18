/* Ghidra pseudocode, not original source. Address: 0043f040 */

undefined2 * __cdecl FUN_0043f040(undefined2 *param_1,uint param_2,uint param_3)

{
  byte bVar1;
  byte bVar2;
  undefined1 *puVar3;
  uint uVar4;
  byte bVar5;
  undefined3 extraout_var;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_EDX;
  undefined4 extraout_EDX_00;
  undefined4 extraout_EDX_01;
  undefined4 extraout_EDX_02;
  undefined4 extraout_EDX_03;
  int local_30;
  int local_2c;
  uint local_20;
  undefined4 local_10;
  undefined4 local_c;
  uint local_8;
  undefined3 uVar7;
  
  FUN_00418cd0(&local_10,0xff,0xff);
  local_c = CONCAT22(local_c._2_2_,(short)param_2);
  FUN_0045f710(&local_8);
  bVar5 = 0;
  uVar7 = extraout_var;
  do {
    if (3 < bVar5) {
LAB_0043f1ec:
      if ((local_10 & 0xff) == 0xff) {
        local_20 = 0xffff;
        for (bVar5 = 0; bVar5 < DAT_004b422d; bVar5 = bVar5 + 1) {
          local_c = (uint)CONCAT21(local_c._2_2_,bVar5) << 8;
          for (bVar1 = 0; bVar1 < DAT_004b422c; bVar1 = bVar1 + 1) {
            local_c = CONCAT31(local_c._1_3_,bVar1);
            bVar2 = FUN_00435884((byte *)&local_c);
            if (bVar2 == 0xff) {
              bVar2 = FUN_00435991((byte *)&local_c);
              uVar4 = FUN_00443070(&DAT_004ae4e0 + (param_3 & 0xff) * 0x3c,(uint)bVar2);
              if ((uVar4 & 0xff) != 0xff) {
                if ((int)((param_2 >> 8 & 0xff) - (uint)bVar5) < 0) {
                  local_2c = -((param_2 >> 8 & 0xff) - (uint)bVar5);
                }
                else {
                  local_2c = (param_2 >> 8 & 0xff) - (uint)bVar5;
                }
                if ((int)((param_2 & 0xff) - (uint)bVar1) < 0) {
                  local_30 = -((param_2 & 0xff) - (uint)bVar1);
                }
                else {
                  local_30 = (param_2 & 0xff) - (uint)bVar1;
                }
                if ((uint)(local_2c + local_30) < local_20) {
                  local_10._0_2_ = CONCAT11(bVar5,bVar1);
                  local_20 = local_2c + local_30;
                }
              }
            }
          }
        }
      }
      *param_1 = (undefined2)local_10;
      return param_1;
    }
    if ((local_c & 0xff) == 0xff) {
      puVar3 = FUN_004359f5((undefined1 *)&local_c,CONCAT31(uVar7,bVar5));
      FUN_004065a0(&local_c,puVar3);
      uVar6 = extraout_ECX;
    }
    else {
      bVar1 = FUN_00435884((byte *)&local_c);
      uVar6 = extraout_EDX;
      if (bVar1 == 0xff) {
        bVar1 = FUN_00435991((byte *)&local_c);
        uVar4 = FUN_00443070(&DAT_004ae4e0 + (param_3 & 0xff) * 0x3c,(uint)bVar1);
        uVar6 = extraout_EDX_00;
        if ((uVar4 & 0xff) != 0xff) {
          FUN_004065a0(&local_10,(undefined1 *)&local_c);
          goto LAB_0043f1ec;
        }
      }
      puVar3 = (undefined1 *)0x0;
      bVar1 = 0;
      while (bVar1 < 4) {
        puVar3 = FUN_004359f5((undefined1 *)&local_c,CONCAT31((int3)((uint)uVar6 >> 8),bVar1));
        puVar3 = FUN_004065a0(&local_8,puVar3);
        uVar6 = extraout_EDX_01;
        if ((local_8 & 0xff) != 0xff) {
          bVar2 = FUN_00435884((byte *)&local_8);
          puVar3 = (undefined1 *)(uint)bVar2;
          uVar6 = extraout_EDX_02;
          if (puVar3 == (undefined1 *)0xff) {
            bVar2 = FUN_00435991((byte *)&local_8);
            uVar4 = FUN_00443070(&DAT_004ae4e0 + (param_3 & 0xff) * 0x3c,(uint)bVar2);
            puVar3 = (undefined1 *)(uVar4 & 0xff);
            uVar6 = extraout_EDX_03;
            if (puVar3 != (undefined1 *)0xff) {
              puVar3 = FUN_004065a0(&local_10,(undefined1 *)&local_8);
              break;
            }
          }
        }
        bVar1 = bVar1 + 1;
        puVar3 = (undefined1 *)CONCAT31((int3)((uint)puVar3 >> 8),bVar1);
      }
      if ((local_10 & 0xff) != 0xff) goto LAB_0043f1ec;
      puVar3 = FUN_004359f5((undefined1 *)&local_c,CONCAT31((int3)((uint)puVar3 >> 8),bVar5));
      FUN_004065a0(&local_c,puVar3);
      uVar6 = extraout_ECX_00;
    }
    uVar7 = (undefined3)((uint)uVar6 >> 8);
    bVar5 = bVar5 + 1;
  } while( true );
}

