/* Ghidra pseudocode, not original source. Address: 004075a7 */

int __fastcall FUN_004075a7(ushort *param_1)

{
  byte bVar1;
  byte bVar2;
  ushort uVar3;
  undefined2 extraout_var;
  int local_10;
  int iVar4;
  
  uVar3 = FUN_00409500(param_1);
  iVar4 = CONCAT22(extraout_var,uVar3);
  bVar1 = FUN_00409540(0x4b0770);
  if (iVar4 == 0) {
    bVar2 = FUN_00409560(0x4b0770);
    if (bVar2 < 2) {
      bVar1 = bVar1 & 0xf;
      if (bVar1 == 1) {
        local_10 = 1;
      }
      else if (bVar1 == 2) {
        local_10 = 2;
      }
      else if (bVar1 == 3) {
        local_10 = 3;
      }
      else {
        local_10 = 0;
      }
    }
    else {
      bVar1 = bVar1 & 0xf;
      if (bVar1 == 1) {
        local_10 = 5;
      }
      else if (bVar1 == 2) {
        local_10 = 6;
      }
      else if (bVar1 == 3) {
        local_10 = 7;
      }
      else {
        local_10 = 4;
      }
    }
  }
  else if (iVar4 == 1) {
    if ((bVar1 & 0xf) == 4) {
      local_10 = 0xe0;
    }
    else if ((bVar1 & 0x80) == 0) {
      local_10 = 0xdf;
    }
    else {
      local_10 = *(int *)(param_1 + 2) + 7;
    }
  }
  else if (iVar4 == 0x23) {
    if ((bVar1 & 0x10) == 0) {
      local_10 = *(int *)(param_1 + 2) + 7;
    }
    else {
      local_10 = 0xd6;
    }
  }
  else if (iVar4 == 8) {
    if ((bVar1 & 0x20) == 0) {
      local_10 = *(int *)(param_1 + 2) + 7;
    }
    else {
      local_10 = 0xe2;
    }
  }
  else if (iVar4 == 4) {
    if ((bVar1 & 0x40) == 0) {
      local_10 = *(int *)(param_1 + 2) + 7;
    }
    else {
      local_10 = 0xe3;
    }
  }
  else {
    local_10 = *(int *)(param_1 + 2) + 7;
  }
  return local_10;
}

