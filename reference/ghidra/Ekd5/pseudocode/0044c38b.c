/* Ghidra pseudocode, not original source. Address: 0044c38b */

undefined2 * FUN_0044c38b(undefined2 *param_1,int param_2)

{
  char cVar1;
  undefined1 *puVar2;
  byte bVar3;
  undefined2 local_c [2];
  int local_8;
  
  local_8 = 0;
  FUN_0045f710(local_c);
  local_c[0] = 0;
  bVar3 = 0;
  while ((bVar3 < 0xf && (local_8 == 0))) {
    cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
    if (cVar1 == '\x02') {
      puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
      FUN_004065a0(local_c,puVar2);
      local_8 = 1;
    }
    bVar3 = bVar3 + 1;
  }
  if ((param_2 == 0) || (local_8 != 0)) {
    if (local_8 == 0) {
      bVar3 = 0x23;
      while ((bVar3 < 0x73 && (local_8 == 0))) {
        cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        if (cVar1 == '\x02') {
          puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
          FUN_004065a0(local_c,puVar2);
          local_8 = 1;
        }
        bVar3 = bVar3 + 1;
      }
      bVar3 = 0xf;
      while ((bVar3 < 0x23 && (local_8 == 0))) {
        cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        if (cVar1 == '\x02') {
          puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
          FUN_004065a0(local_c,puVar2);
          local_8 = 1;
        }
        bVar3 = bVar3 + 1;
      }
    }
  }
  else {
    bVar3 = 0xf;
    while ((bVar3 < 0x23 && (local_8 == 0))) {
      cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
      if (cVar1 == '\x02') {
        puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        FUN_004065a0(local_c,puVar2);
        local_8 = 1;
      }
      bVar3 = bVar3 + 1;
    }
    bVar3 = 0x23;
    while ((bVar3 < 0x73 && (local_8 == 0))) {
      cVar1 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
      if (cVar1 == '\x02') {
        puVar2 = (undefined1 *)FUN_00403360((int)(&DAT_004b2c50 + (uint)bVar3 * 0x24));
        FUN_004065a0(local_c,puVar2);
        local_8 = 1;
      }
      bVar3 = bVar3 + 1;
    }
  }
  *param_1 = local_c[0];
  return param_1;
}

