/* Ghidra pseudocode, not original source. Address: 0040e56b */

/* WARNING: Removing unreachable block (ram,0x0040e85c) */

int __cdecl FUN_0040e56b(undefined4 *param_1)

{
  bool bVar1;
  byte *pbVar2;
  byte bVar3;
  int iVar4;
  byte *pbVar5;
  int local_64;
  int local_58;
  int local_50;
  uint *local_4c;
  byte *local_48;
  int local_44;
  int local_40;
  byte local_3c;
  int local_38;
  uint local_34;
  undefined4 local_30;
  uint local_2c;
  int local_28;
  byte local_24 [20];
  byte *local_10;
  int local_c;
  byte *local_8;
  
  local_8 = &DAT_00492e30;
  local_4c = param_1 + 1;
  local_50 = 0;
  local_48 = (byte *)*param_1;
LAB_0040e596:
  do {
    while( true ) {
      bVar3 = *local_48;
      local_2c = CONCAT31(local_2c._1_3_,bVar3);
      pbVar5 = local_48 + 1;
      if ((bVar3 == 0) || (local_50 != 0)) {
        *local_8 = 0;
        return local_50;
      }
      if (bVar3 == 0x25) break;
      local_48 = pbVar5;
      if (DAT_00492f30 == 1) {
        *local_8 = bVar3;
        local_8 = local_8 + 1;
      }
      else {
        local_50 = FUN_0040edc0(&DAT_00492f38,bVar3);
      }
    }
    local_10 = local_24;
    local_40 = 6;
    local_c = 0;
    local_44 = 0;
    local_38 = 0;
    local_30 = 0;
    pbVar2 = pbVar5;
    if (*pbVar5 == 0x2d) {
      pbVar2 = local_48 + 2;
    }
    local_48 = pbVar2;
    local_34 = (uint)(*pbVar5 == 0x2d);
    bVar3 = *local_48;
    local_2c = CONCAT31(local_2c._1_3_,bVar3);
    local_3c = (-(bVar3 != 0x30) & 0xf0U) + 0x30;
    iVar4 = FUN_0040fac0(bVar3);
    if (iVar4 == 0) {
      local_58 = 0;
    }
    else {
      local_58 = FUN_0040ea71((int *)&local_48);
    }
    local_28 = local_58;
    bVar3 = *local_48;
    local_2c = CONCAT31(local_2c._1_3_,bVar3);
    local_48 = local_48 + 1;
    if (bVar3 == 0x2e) {
      local_40 = FUN_0040ea71((int *)&local_48);
      local_38 = 1;
      local_2c = CONCAT31(local_2c._1_3_,*local_48);
      local_48 = local_48 + 1;
    }
    if ((local_2c & 0xff) == 0x6c) {
      local_44 = 1;
      local_2c = CONCAT31(local_2c._1_3_,*local_48);
      local_48 = local_48 + 1;
    }
    bVar3 = FUN_0040fb00((byte)local_2c);
    switch(bVar3) {
    case 0:
      return 0;
    default:
      if (DAT_00492f30 == 1) {
        *local_8 = (byte)local_2c;
        local_8 = local_8 + 1;
      }
      else {
        local_50 = FUN_0040edc0(&DAT_00492f38,(byte)local_2c);
      }
      goto LAB_0040e596;
    case 0x43:
      *local_10 = (byte)*local_4c;
      local_10 = local_10 + 1;
      local_28 = local_28 + -1;
      break;
    case 0x44:
      if ((local_44 == 0) || (-1 < (int)*local_4c)) {
        if ((local_44 == 0) && ((int)*local_4c < 0)) {
          *local_4c = -*local_4c;
          *local_10 = 0x2d;
          local_10 = local_10 + 1;
          local_28 = local_28 + -1;
        }
      }
      else {
        *local_4c = -*local_4c;
        *local_10 = 0x2d;
        local_10 = local_10 + 1;
        local_28 = local_28 + -1;
      }
    case 0x55:
      if (local_44 == 0) {
        local_64 = FUN_0040e501(local_4c + 1,(int *)&local_10,*local_4c);
      }
      else {
        local_64 = FUN_0040e499(&local_10,(int *)&local_10,*local_4c);
      }
      local_28 = local_28 - local_64;
      break;
    case 0x53:
      local_10 = (byte *)*local_4c;
      if (local_10 == (byte *)0x0) {
        local_10 = &DAT_00492f84;
      }
      iVar4 = FUN_0047fc5a((char *)local_10);
      local_28 = local_28 - iVar4;
      goto LAB_0040e840;
    }
    local_38 = 0;
    *local_10 = 0;
    local_10 = local_24;
LAB_0040e840:
    local_4c = local_4c + 1;
    if (local_34 == 0) {
      while (iVar4 = local_28 + -1, bVar1 = 0 < local_28, local_28 = iVar4, bVar1) {
        if (DAT_00492f30 == 1) {
          *local_8 = local_3c;
          local_8 = local_8 + 1;
        }
        else {
          local_50 = FUN_0040edc0(&DAT_00492f38,local_3c);
        }
      }
    }
    for (; *local_10 != 0; local_10 = local_10 + 1) {
      if (((local_38 == 0) || (0 < local_40)) && ((local_c == 0 || (*local_10 != 0x20)))) {
        if (((local_c == 0) || (*local_10 != 0xa1)) || (local_10[1] != 0xa1)) {
          if (DAT_00492f30 == 1) {
            *local_8 = *local_10;
            local_8 = local_8 + 1;
          }
          else {
            local_50 = FUN_0040edc0(&DAT_00492f38,*local_10);
          }
          local_40 = local_40 + -1;
        }
        else {
          local_10 = local_10 + 1;
        }
      }
    }
    if (local_34 != 0) {
      while (iVar4 = local_28 + -1, bVar1 = 0 < local_28, local_28 = iVar4, bVar1) {
        if (DAT_00492f30 == 1) {
          *local_8 = 0x20;
          local_8 = local_8 + 1;
        }
        else {
          local_50 = FUN_0040edc0(&DAT_00492f38,0x20);
        }
      }
    }
  } while( true );
}

