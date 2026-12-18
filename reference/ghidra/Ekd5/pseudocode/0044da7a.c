/* Ghidra pseudocode, not original source. Address: 0044da7a */

void FUN_0044da7a(int param_1)

{
  char cVar1;
  char cVar2;
  bool bVar3;
  byte bVar4;
  undefined2 *puVar5;
  int iVar6;
  undefined3 extraout_var;
  uint uVar7;
  undefined2 local_18 [2];
  uint local_14;
  uint local_10;
  undefined1 local_c;
  char local_8;
  
  if (param_1 == 0) {
    local_c = 0x23;
    local_14 = CONCAT31(local_14._1_3_,0x73);
  }
  else {
    local_c = 0;
    local_14 = CONCAT31(local_14._1_3_,0x23);
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,0xff);
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_8 = '\0';
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if (cVar1 == '\x02') {
      puVar5 = (undefined2 *)FUN_00403360((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
      local_18[0] = *puVar5;
      iVar6 = FUN_004351c0((byte *)local_18);
      if ((iVar6 != 0) &&
         (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
         cVar2 == -1)) {
        local_8 = local_8 + '\x01';
        FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
      }
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if (((cVar1 == '\x02') &&
        (bVar3 = FUN_0043a1f4((uint *)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)),
        CONCAT31(extraout_var,bVar3) != 0)) &&
       (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
       cVar2 == -1)) {
      local_8 = local_8 + '\x01';
      FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if ((cVar1 == '\x02') &&
       (iVar6 = FUN_0043ffed((int *)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), iVar6 != 0)) {
      bVar4 = FUN_0041df70((int *)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
      uVar7 = FUN_00406906(bVar4);
      if (((uVar7 & 0xff) != 9) &&
         (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
         cVar2 == -1)) {
        local_8 = local_8 + '\x01';
        FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
      }
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if (((cVar1 == '\x02') &&
        (iVar6 = FUN_0044005d((int *)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), iVar6 != 0)) &&
       (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
       cVar2 == -1)) {
      local_8 = local_8 + '\x01';
      FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if (((cVar1 == '\x02') &&
        (iVar6 = FUN_0043ff6e((int *)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), iVar6 != 0)) &&
       (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
       cVar2 == -1)) {
      local_8 = local_8 + '\x01';
      FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  local_10 = CONCAT31(local_10._1_3_,local_c);
  while ((local_10 & 0xff) < (local_14 & 0xff)) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24));
    if ((cVar1 == '\x02') &&
       (cVar2 = FUN_00425ab0((int)(&DAT_004b2c50 + (local_10 & 0xff) * 0x24)), cVar1 = local_8,
       cVar2 == -1)) {
      local_8 = local_8 + '\x01';
      FUN_0044f980(&DAT_004b2c50 + (local_10 & 0xff) * 0x24,cVar1);
    }
    local_10 = CONCAT31(local_10._1_3_,(char)local_10 + '\x01');
  }
  return;
}

