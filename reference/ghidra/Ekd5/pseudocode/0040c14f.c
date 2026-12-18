/* Ghidra pseudocode, not original source. Address: 0040c14f */

uint FUN_0040c14f(void)

{
  bool bVar1;
  byte bVar2;
  uint in_EAX;
  undefined3 extraout_var;
  undefined1 local_80;
  uint local_7c;
  uint local_78;
  uint auStack_74 [26];
  uint local_c;
  uint local_8;
  
  local_8 = 0;
  local_c = 0;
  local_78 = 0;
  while (local_78 < 0x1a) {
    bVar1 = FUN_0041a190(local_78);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + local_78 * 0x48));
      auStack_74[local_c] = (uint)bVar2;
      local_c = local_c + 1;
    }
    in_EAX = local_78 + 1;
    local_78 = in_EAX;
  }
  for (local_78 = 0; local_78 < local_c; local_78 = local_78 + 1) {
    local_7c = 0;
    while (local_7c < local_c - 1) {
      if (auStack_74[local_7c] < auStack_74[local_7c + 1]) {
        local_8 = auStack_74[local_7c];
        auStack_74[local_7c] = auStack_74[local_7c + 1];
        auStack_74[local_7c + 1] = local_8;
      }
      in_EAX = local_7c + 1;
      local_7c = in_EAX;
    }
  }
  local_78 = 0;
  while ((local_78 < local_c && (local_78 < 0xf))) {
    local_8 = local_8 + auStack_74[local_78];
    in_EAX = local_78 + 1;
    local_78 = in_EAX;
  }
  if (local_78 == 0) {
    local_8._0_1_ = 1;
  }
  else {
    if (local_8 / local_78 < 2) {
      local_80 = 1;
    }
    else {
      local_80 = (undefined1)(local_8 / local_78);
    }
    in_EAX = local_8 / local_78;
    local_8._0_1_ = local_80;
  }
  return CONCAT31((int3)(in_EAX >> 8),(undefined1)local_8);
}

