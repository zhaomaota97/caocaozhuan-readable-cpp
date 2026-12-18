/* Ghidra pseudocode, not original source. Address: 0045afca */

undefined4 FUN_0045afca(int param_1,uint param_2,int param_3)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined1 *puVar5;
  undefined4 extraout_ECX;
  undefined4 extraout_ECX_00;
  undefined4 extraout_ECX_01;
  undefined4 extraout_ECX_02;
  undefined4 extraout_ECX_03;
  undefined4 uVar6;
  undefined4 extraout_EDX;
  uint uVar7;
  undefined1 local_1c [4];
  uint local_18;
  undefined4 local_14;
  uint local_10;
  uint local_c;
  undefined4 local_8;
  
  local_14 = 0;
  FUN_0045f710(local_1c);
  FUN_0045f710(&local_8);
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    if (param_2 < 0x200) {
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_1 * 0x48));
      local_10 = CONCAT31(local_10._1_3_,bVar2);
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_2 * 0x48));
      local_c = CONCAT31(local_c._1_3_,bVar2);
      if (((((local_10 & 0xff) != 0xff) && (bVar2 != 0xff)) &&
          (cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar3 == '\x02'))
         && (((cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (local_c & 0xff) * 0x24)), cVar3 == '\x02'
              && (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), iVar4 != 0)
              ) && (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_c & 0xff) * 0x24)), iVar4 != 0
                   )))) {
        puVar5 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
        FUN_004065a0(local_1c,puVar5);
        local_18 = local_18 & 0xffffff00;
        uVar6 = extraout_ECX;
        while ((local_18 & 0xff) < 8) {
          puVar5 = FUN_004359f5(local_1c,CONCAT31((int3)((uint)uVar6 >> 8),(char)local_18));
          FUN_004065a0(&local_8,puVar5);
          uVar6 = extraout_ECX_00;
          if (((local_8 & 0xff) != 0xff) &&
             (uVar7 = local_c & 0xff, bVar2 = FUN_00435884((byte *)&local_8),
             uVar6 = extraout_ECX_01, uVar7 == bVar2)) {
            if (param_3 != 0) {
              return 1;
            }
            iVar4 = FUN_0045b2a8(local_10 & 0xff,(char)local_c);
            uVar6 = extraout_ECX_02;
            if (iVar4 != 0) {
              iVar4 = FUN_0045b2a8(CONCAT31((int3)((uint)extraout_EDX >> 8),(char)local_c),
                                   (char)local_10);
              uVar6 = extraout_ECX_03;
              if (iVar4 != 0) {
                return 1;
              }
            }
          }
          local_18 = CONCAT31(local_18._1_3_,(char)local_18 + '\x01');
        }
      }
    }
    else {
      bVar2 = FUN_00477adc((ushort *)(&DAT_004a1b68 + param_1 * 0x48));
      local_10 = CONCAT31(local_10._1_3_,bVar2);
      if (((bVar2 != 0xff) &&
          (cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar2 * 0x24)), cVar3 == '\x02')) &&
         (iVar4 = FUN_00472c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), iVar4 != 0)) {
        puVar5 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
        puVar5 = FUN_004065a0(local_1c,puVar5);
        local_18 = local_18 & 0xffffff00;
        while ((local_18 & 0xff) < 8) {
          puVar5 = FUN_004359f5(local_1c,CONCAT31((int3)((uint)puVar5 >> 8),(char)local_18));
          puVar5 = FUN_004065a0(&local_8,puVar5);
          if ((local_8 & 0xff) != 0xff) {
            iVar4 = FUN_0045b371(param_2,(byte)local_8,local_8._1_1_);
            puVar5 = (undefined1 *)0x0;
            if (iVar4 != 0) {
              return 1;
            }
          }
          local_18 = CONCAT31(local_18._1_3_,(char)local_18 + '\x01');
        }
      }
    }
  }
  return local_14;
}

