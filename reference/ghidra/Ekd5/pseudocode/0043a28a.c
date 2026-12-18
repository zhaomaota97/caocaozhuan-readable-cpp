/* Ghidra pseudocode, not original source. Address: 0043a28a */

void __fastcall FUN_0043a28a(uint *param_1,undefined4 param_2)

{
  bool bVar1;
  bool bVar2;
  char cVar3;
  uint uVar4;
  undefined4 *puVar5;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  undefined2 *puVar6;
  int iVar7;
  undefined3 extraout_var_01;
  undefined4 extraout_EDX;
  char *pcVar8;
  undefined1 uVar9;
  uint local_1c;
  uint local_18;
  byte local_14;
  undefined1 local_13;
  undefined2 local_10 [2];
  undefined1 local_c;
  uint local_8;
  
  local_c = FUN_0043f8be((int *)param_1,param_2);
  DAT_004b2c24 = 0;
  uVar9 = 0xff;
  uVar4 = (uint)DAT_004b422c * (uint)DAT_004b422d;
  puVar5 = (undefined4 *)FUN_0040e090(&DAT_004aab68);
  FUN_0047fd13(puVar5,uVar4,uVar9);
  local_8 = local_8 & 0xffffff00;
  while ((local_8 & 0xff) < 0x73) {
    bVar1 = FUN_00406710((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
    bVar2 = FUN_00406710((int)param_1);
    if (CONCAT31(extraout_var,bVar1) != CONCAT31(extraout_var_00,bVar2)) {
      cVar3 = FUN_00418c90((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
      if (cVar3 == '\x02') {
        puVar6 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (local_8 & 0xff) * 0x24));
        local_10[0] = *puVar6;
        FUN_00436586(&DAT_004b2c50 + (local_8 & 0xff) * 0x24,(byte *)local_10,
                     CONCAT31((int3)((uint)extraout_EDX >> 8),local_c),0,'\0');
      }
    }
    local_8 = CONCAT31(local_8._1_3_,(char)local_8 + '\x01');
  }
  uVar9 = 0;
  uVar4 = (uint)DAT_004b422c * (uint)DAT_004b422d;
  iVar7 = FUN_0047fa40(&DAT_004aab68,0,0,4);
  FUN_0047fd13((undefined4 *)(iVar7 + 0x640),uVar4,uVar9);
  bVar1 = FUN_0043a1f4(param_1);
  if (CONCAT31(extraout_var_01,bVar1) != 0) {
    cVar3 = FUN_00425ad0((int)param_1);
    if (cVar3 != '\x02') {
      cVar3 = FUN_00425ad0((int)param_1);
      if (cVar3 != '\x04') {
        FUN_0045f710(&local_14);
        for (local_18 = 0; local_18 < DAT_004b422d; local_18 = local_18 + 1) {
          for (local_1c = 0; local_1c < DAT_004b422c; local_1c = local_1c + 1) {
            local_14 = (byte)local_1c;
            local_13 = (undefined1)local_18;
            iVar7 = FUN_004351c0(&local_14);
            if (iVar7 != 0) {
              iVar7 = FUN_0047fa40(&DAT_004aab68,0,0,4);
              pcVar8 = (char *)(iVar7 + 0x640 + local_1c + local_18 * DAT_004b422c);
              *pcVar8 = *pcVar8 + '2';
            }
          }
        }
        DAT_004b2c24 = DAT_004b2c24 | 1;
      }
    }
  }
  DAT_004b2c4c = 0;
  DAT_004b2c28 = 0xff;
  DAT_004b2c20 = 0xff;
  DAT_004b2c44 = 0xff;
  return;
}

