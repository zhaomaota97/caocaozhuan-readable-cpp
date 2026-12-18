/* Ghidra pseudocode, not original source. Address: 004129a4 */

undefined4 __cdecl FUN_004129a4(void *param_1)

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
  uint uVar13;
  uint *puVar14;
  undefined1 local_40;
  undefined1 local_3c;
  undefined1 local_38;
  undefined1 local_34;
  undefined1 local_30;
  uint local_2c;
  uint local_28;
  undefined1 local_1c;
  uint local_18;
  uint local_14;
  int local_8;
  
  uVar2 = FUN_0041885a();
  bVar1 = (char)uVar2 + DAT_00496e23;
  if ((char)bVar1 < '\x01') {
    bVar1 = 1;
  }
  local_8 = 0x23;
  while( true ) {
    if (0x72 < local_8) {
      return 1;
    }
    uVar2 = FUN_004183f7(param_1,2);
    if ((uVar2 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar3 = FUN_004183f7(param_1,0x26);
    local_18 = uVar3 & 0xffff;
    if ((uVar3 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar4 = FUN_004183f7(param_1,0x26);
    local_14 = uVar4 & 0xffff;
    if ((uVar4 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar5 = FUN_004183f7(param_1,4);
    if (uVar5 == 0x80000000) {
      return 5;
    }
    uVar6 = FUN_004183f7(param_1,4);
    if (uVar6 == 0x80000000) {
      return 5;
    }
    uVar7 = FUN_004183f7(param_1,0x2b);
    if ((uVar7 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar8 = FUN_004183f7(param_1,0x3e);
    local_2c = uVar8 & 0xffff;
    if ((uVar8 & 0xffff) == 0x8000) break;
    uVar9 = FUN_004183f7(param_1,0x45);
    local_34 = (undefined1)uVar9;
    if ((uVar9 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar10 = FUN_004183f7(param_1,7);
    local_28 = uVar10 & 0xffff;
    if ((uVar10 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar11 = FUN_004183f7(param_1,2);
    if ((uVar11 & 0xffff) == 0x8000) {
      return 5;
    }
    uVar12 = FUN_004183f7(param_1,4);
    if (uVar12 == 0x80000000) {
      return 5;
    }
    uVar13 = FUN_004183f7(param_1,4);
    if (uVar13 == 0x80000000) {
      return 5;
    }
    if ((uVar2 & 0xffff) != 0xffff) {
      if ((uVar3 & 0xffff) == 0xffff) {
        local_18 = 0;
      }
      if ((uVar4 & 0xffff) == 0xffff) {
        local_14 = 0;
      }
      if ((uVar10 & 0xffff) == 0xffff) {
        local_28 = 1;
      }
      if ((uVar9 & 0xffff) == 0xffff) {
        local_34 = 2;
      }
      if ((uVar8 & 0xffff) == 0xffff) {
        local_2c = 0;
      }
      if (local_2c < 0x33) {
        uVar3 = FUN_0047fab5(bVar1,(byte)local_2c,0x32);
        local_2c._0_1_ = (byte)uVar3;
      }
      else {
        local_2c._0_1_ = (byte)local_2c - 0x32;
        local_2c._0_1_ = FUN_0047fad0(bVar1,(byte)local_2c);
        if ((byte)local_2c == '\0') {
          local_2c._0_1_ = '\x01';
        }
      }
      puVar14 = (uint *)FUN_00418dd0(&DAT_00492f90,local_8);
      *puVar14 = uVar2 & 0xffff;
      local_30 = (undefined1)uVar7;
      uVar2 = FUN_00449b27(local_30);
      puVar14[2] = -(uint)(local_18 != 0) & 2 | 1 | -(uint)(local_14 != 0) & 4 | uVar2;
      local_38 = (undefined1)uVar5;
      *(undefined1 *)(puVar14 + 1) = local_38;
      local_40 = (undefined1)uVar6;
      *(undefined1 *)((int)puVar14 + 5) = local_40;
      *(byte *)((int)puVar14 + 0x11) = (byte)local_2c;
      *(undefined1 *)(puVar14 + 4) = local_34;
      *(undefined1 *)(puVar14 + 3) = (undefined1)local_28;
      switch(local_28) {
      case 0:
        break;
      case 3:
      case 5:
        *(short *)((int)puVar14 + 0xe) = (short)uVar11;
        break;
      case 4:
      case 6:
        local_3c = (undefined1)uVar12;
        *(undefined1 *)((int)puVar14 + 0xe) = local_3c;
        local_1c = (undefined1)uVar13;
        *(undefined1 *)((int)puVar14 + 0xf) = local_1c;
      }
      puVar14[5] = 0;
      puVar14[6] = 0;
      puVar14[7] = 0;
      *(undefined1 *)(puVar14 + 8) = 1;
      *(undefined1 *)((int)puVar14 + 0x21) = 1;
    }
    local_8 = local_8 + 1;
  }
  return 5;
}

