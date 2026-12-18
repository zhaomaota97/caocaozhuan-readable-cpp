/* Ghidra pseudocode, not original source. Address: 004125c5 */

undefined4 __cdecl FUN_004125c5(void *param_1)

{
  byte bVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  uint uVar10;
  uint uVar11;
  uint uVar12;
  uint *puVar13;
  undefined1 local_3c;
  undefined1 local_38;
  undefined1 local_34;
  undefined1 local_30;
  undefined1 local_2c;
  uint local_28;
  uint local_24;
  undefined1 local_18;
  uint local_14;
  int local_8;
  
  uVar2 = FUN_0041885a();
  bVar1 = (char)uVar2 + DAT_00496e23;
  if ((char)bVar1 < '\x01') {
    bVar1 = 1;
  }
  local_8 = 0xf;
  while( true ) {
    if (0x22 < local_8) {
      return 1;
    }
    uVar2 = FUN_004183f7(param_1,2);
    if ((uVar2 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar3 = FUN_004183f7(param_1,0x26);
    local_14 = uVar3 & 0xffff;
    if ((uVar3 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar4 = FUN_004183f7(param_1,4);
    if (uVar4 == 0x80000000) {
      return 5;
    }
    uVar5 = FUN_004183f7(param_1,4);
    if (uVar5 == 0x80000000) {
      return 5;
    }
    uVar6 = FUN_004183f7(param_1,0x2b);
    if ((uVar6 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar7 = FUN_004183f7(param_1,0x3e);
    local_28 = uVar7 & 0xffff;
    if ((uVar7 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar8 = FUN_004183f7(param_1,0x45);
    local_30 = (undefined1)uVar8;
    if ((uVar8 & 0xffff) == 0x8000) break;
    uVar9 = FUN_004183f7(param_1,7);
    local_24 = uVar9 & 0xffff;
    if ((uVar9 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar10 = FUN_004183f7(param_1,2);
    if ((uVar10 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar11 = FUN_004183f7(param_1,4);
    if (uVar11 == 0x80000000) {
      return 5;
    }
    uVar12 = FUN_004183f7(param_1,4);
    if (uVar12 == 0x80000000) {
      return 5;
    }
    if ((uVar2 & 0xffff) != 0xffff) {
      if ((uVar3 & 0xffff) == 0xffff) {
        local_14 = 0;
      }
      if ((uVar9 & 0xffff) == 0xffff) {
        local_24 = 1;
      }
      if ((uVar7 & 0xffff) == 0xffff) {
        local_28 = 0;
      }
      if ((uVar8 & 0xffff) == 0xffff) {
        local_30 = 2;
      }
      if (local_28 < 0x33) {
        uVar3 = FUN_0047fab5(bVar1,(byte)local_28,0x32);
        local_28._0_1_ = (byte)uVar3;
      }
      else {
        local_28._0_1_ = (byte)local_28 - 0x32;
        local_28._0_1_ = FUN_0047fad0(bVar1,(byte)local_28);
        if ((byte)local_28 == '\0') {
          local_28._0_1_ = '\x01';
        }
      }
      puVar13 = (uint *)FUN_00418dd0(&DAT_00492f90,local_8);
      *puVar13 = uVar2 & 0xffff;
      local_34 = (undefined1)uVar4;
      *(undefined1 *)(puVar13 + 1) = local_34;
      local_3c = (undefined1)uVar5;
      *(undefined1 *)((int)puVar13 + 5) = local_3c;
      local_2c = (undefined1)uVar6;
      uVar2 = FUN_00449b27(local_2c);
      puVar13[2] = -(uint)(local_14 != 0) & 4 | 2 | uVar2;
      *(byte *)((int)puVar13 + 0x11) = (byte)local_28;
      *(undefined1 *)(puVar13 + 4) = local_30;
      *(undefined1 *)(puVar13 + 3) = (undefined1)local_24;
      switch(local_24) {
      case 0:
        break;
      case 3:
      case 5:
        *(short *)((int)puVar13 + 0xe) = (short)uVar10;
        break;
      case 4:
      case 6:
        local_38 = (undefined1)uVar11;
        *(undefined1 *)((int)puVar13 + 0xe) = local_38;
        local_18 = (undefined1)uVar12;
        *(undefined1 *)((int)puVar13 + 0xf) = local_18;
      }
      puVar13[5] = 0;
      puVar13[6] = 0;
      puVar13[7] = 0;
      *(undefined1 *)(puVar13 + 8) = 1;
      *(undefined1 *)((int)puVar13 + 0x21) = 1;
    }
    local_8 = local_8 + 1;
  }
  return 5;
}

