/* Ghidra pseudocode, not original source. Address: 0040c28c */

void __cdecl FUN_0040c28c(uint param_1,int param_2,uint param_3)

{
  bool bVar1;
  byte bVar2;
  undefined3 extraout_var;
  undefined2 *puVar3;
  undefined3 extraout_var_00;
  undefined1 *puVar4;
  int iVar5;
  undefined2 extraout_var_01;
  undefined4 uVar6;
  undefined4 extraout_ECX;
  undefined1 extraout_var_02;
  undefined1 extraout_var_03;
  char cVar7;
  uint uVar8;
  int iVar9;
  uint local_30;
  undefined2 local_2c [2];
  undefined2 local_28 [2];
  undefined2 local_24 [2];
  undefined *local_20;
  undefined2 local_1c;
  undefined1 local_1a;
  uint local_18;
  undefined2 local_14;
  undefined1 local_12;
  byte local_10;
  undefined3 uStack_f;
  undefined2 local_c;
  undefined1 local_a;
  uint local_8;
  
  local_8 = 0;
  if (param_1 < 0x200) {
    local_20 = &DAT_004a1b68 + param_1 * 0x48;
    if ((param_2 == 0xffff) || (param_2 == 0xff)) {
      bVar1 = FUN_0041a190(param_1);
      if (CONCAT31(extraout_var,bVar1) != 0) {
        puVar3 = FUN_0040e030(local_20,local_24,0);
        local_1c = *puVar3;
        local_1a = *(undefined1 *)(puVar3 + 1);
        puVar3 = FUN_0040e030(local_20,local_28,1);
        local_14 = *puVar3;
        local_12 = *(undefined1 *)(puVar3 + 1);
        puVar3 = FUN_0040e030(local_20,local_2c,2);
        local_c = *puVar3;
        uVar6 = CONCAT22(extraout_var_01,local_c);
        local_a = *(undefined1 *)(puVar3 + 1);
        for (local_18 = 0; local_18 < 3; local_18 = local_18 + 1) {
          FUN_00407dc4(local_20,(undefined1)local_18);
          uVar6 = extraout_ECX;
        }
        FUN_0040d910(&DAT_004b0770,CONCAT13((char)((uint)uVar6 >> 0x18),CONCAT12(local_1a,local_1c))
                    );
        FUN_0040d910(&DAT_004b0770,CONCAT13(extraout_var_02,CONCAT12(local_12,local_14)));
        FUN_0040d910(&DAT_004b0770,CONCAT13(extraout_var_03,CONCAT12(local_a,local_c)));
      }
      FUN_0040dfb0(&DAT_004a1b68 + param_1 * 0x48,0xff);
    }
    else if ((param_2 == 0) && (bVar1 = FUN_0041a190(param_1), CONCAT31(extraout_var_00,bVar1) == 0)
            ) {
      local_8 = FUN_0040c14f();
      local_8 = local_8 & 0xff;
      if (param_3 < 0x33) {
        local_8 = FUN_0047fa89(local_8,param_3,0x32);
      }
      else {
        local_8 = FUN_0047fa9e(local_8,param_3 - 0x32);
      }
      if (local_8 == 0) {
        local_30 = 1;
      }
      else {
        local_30 = local_8;
      }
      local_8 = local_30;
      puVar4 = (undefined1 *)FUN_0040e090(&DAT_004ae4c8);
      FUN_0041b51e((uint *)s_DATA_E5_0048bb60,0,puVar4);
      iVar9 = 0;
      uVar8 = param_1;
      iVar5 = FUN_0040e090(&DAT_004ae4c8);
      FUN_0041b606(iVar5,uVar8,iVar9);
      bVar2 = FUN_00406610((int)(&DAT_004a1b68 + param_1 * 0x48));
      if (bVar2 < 0x27) {
        if (local_8 < 0x1e) {
          cVar7 = 0xe < local_8;
        }
        else {
          cVar7 = '\x02';
        }
        bVar2 = bVar2 + cVar7;
      }
      _local_10 = CONCAT31(uStack_f,bVar2);
      FUN_0040e010(&DAT_004a1b68 + param_1 * 0x48,0);
      FUN_004073b8(&DAT_004a1b68 + param_1 * 0x48,(byte)local_8,0);
      FUN_0040dff0(&DAT_004a1b68 + param_1 * 0x48,local_10);
      FUN_00407fe7(&DAT_004a1b68 + param_1 * 0x48,'\0',1);
      FUN_00407fe7(&DAT_004a1b68 + param_1 * 0x48,'\x01',1);
      FUN_0040dfb0(&DAT_004a1b68 + param_1 * 0x48,0);
    }
  }
  return;
}

