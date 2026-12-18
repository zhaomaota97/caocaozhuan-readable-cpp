/* Ghidra pseudocode, not original source. Address: 0047b75a */

int * __cdecl FUN_0047b75a(int *param_1)

{
  LONG LVar1;
  int iVar2;
  int iVar3;
  int local_78;
  int local_74;
  int local_70;
  int local_6c;
  int local_68;
  int local_64;
  int local_60;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  int local_44;
  int local_40;
  int local_3c;
  int local_38;
  int local_34;
  tagRECT local_18;
  int local_8;
  
  iVar2 = GetSystemMetrics(0x37);
  iVar3 = GetSystemMetrics(4);
  local_78 = FUN_00451a60(0x4b4250);
  local_78 = iVar2 + iVar3 + local_78;
  SystemParametersInfoA(0x30,0,&local_18,0);
  if (local_18.right - local_18.left < 0x280) {
    local_3c = 0x280;
  }
  else {
    local_3c = local_18.right - local_18.left;
  }
  iVar2 = FUN_00455f2e(0x4b4250);
  if (iVar2 < local_3c) {
    local_40 = FUN_00455f2e(0x4b4250);
  }
  else {
    if (local_18.right - local_18.left < 0x280) {
      local_44 = 0x280;
    }
    else {
      local_44 = local_18.right - local_18.left;
    }
    local_40 = local_44;
  }
  if (local_40 < 0x501) {
    if (local_18.right - local_18.left < 0x280) {
      local_4c = 0x280;
    }
    else {
      local_4c = local_18.right - local_18.left;
    }
    iVar2 = FUN_00455f2e(0x4b4250);
    if (iVar2 < local_4c) {
      local_50 = FUN_00455f2e(0x4b4250);
    }
    else {
      if (local_18.right - local_18.left < 0x280) {
        local_54 = 0x280;
      }
      else {
        local_54 = local_18.right - local_18.left;
      }
      local_50 = local_54;
    }
    local_48 = local_50;
  }
  else {
    local_48 = 0x500;
  }
  if (local_18.bottom - local_18.top < 0x1e0) {
    local_58 = 0x1e0;
  }
  else {
    local_58 = local_18.bottom - local_18.top;
  }
  iVar2 = FUN_00455f55(0x4b4250);
  if (iVar2 < local_58) {
    local_5c = FUN_00455f55(0x4b4250);
  }
  else {
    if (local_18.bottom - local_18.top < 0x1e0) {
      local_60 = 0x1e0;
    }
    else {
      local_60 = local_18.bottom - local_18.top;
    }
    local_5c = local_60;
  }
  if (local_5c < 0x401) {
    if (local_18.bottom - local_18.top < 0x1e0) {
      local_68 = 0x1e0;
    }
    else {
      local_68 = local_18.bottom - local_18.top;
    }
    iVar2 = FUN_00455f55(0x4b4250);
    if (iVar2 < local_68) {
      local_6c = FUN_00455f55(0x4b4250);
    }
    else {
      if (local_18.bottom - local_18.top < 0x1e0) {
        local_70 = 0x1e0;
      }
      else {
        local_70 = local_18.bottom - local_18.top;
      }
      local_6c = local_70;
    }
    local_64 = local_6c;
  }
  else {
    local_64 = 0x400;
  }
  LVar1 = local_18.left;
  local_8 = local_18.top;
  iVar2 = FUN_00455f7c(0x4b4250);
  if (iVar2 < (local_48 / 0x30) * 0x30) {
    local_74 = FUN_00455f7c(0x4b4250);
  }
  else {
    local_74 = (local_48 / 0x30) * 0x30;
  }
  iVar2 = FUN_00455fa3(0x4b4250);
  if (local_78 + iVar2 < local_78 + ((local_64 - local_78) / 0x30) * 0x30) {
    iVar2 = FUN_00455fa3(0x4b4250);
  }
  else {
    iVar2 = ((local_64 - local_78) / 0x30) * 0x30;
  }
  local_78 = local_78 + iVar2;
  local_18.left = 0;
  local_18.top = 0;
  local_18.right = local_74;
  local_18.bottom = local_78;
  AdjustWindowRect(&local_18,0x23f0000,0);
  local_34 = ((local_48 - local_18.right) + local_18.left) / 2;
  local_38 = ((local_64 - local_18.bottom) + local_18.top) / 2;
  if (local_34 < 0) {
    local_34 = 0;
  }
  if (local_38 < 0) {
    local_38 = 0;
  }
  *param_1 = local_18.left + local_34 + LVar1;
  param_1[1] = local_38 + local_8;
  param_1[2] = local_18.right + local_34 + LVar1;
  param_1[3] = local_18.bottom + ((local_38 + local_8) - local_18.top);
  return param_1;
}

