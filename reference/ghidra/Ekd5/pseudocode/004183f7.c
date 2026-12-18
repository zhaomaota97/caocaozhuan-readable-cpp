/* Ghidra pseudocode, not original source. Address: 004183f7 */

uint __thiscall FUN_004183f7(void *this,uint param_1)

{
  ushort uVar1;
  bool bVar2;
  uint local_1c;
  uint local_18;
  uint local_14;
  
  if (param_1 == 1) {
    uVar1 = FUN_0040fce2((int)this);
    local_14 = (uint)uVar1;
  }
  else {
    uVar1 = FUN_0040fce2((int)this);
    bVar2 = uVar1 == param_1;
    if (param_1 == 4) {
      if (bVar2) {
        local_14 = FUN_0040fd1a((int)this);
      }
      else {
        local_14 = 0x80000000;
      }
    }
    else if (param_1 == 5) {
      if (bVar2) {
        local_14 = FUN_0040fd4a((int)this);
      }
      else {
        local_18 = 0x80000000;
        local_14 = local_18;
      }
    }
    else if (bVar2) {
      uVar1 = FUN_0040fce2((int)this);
      local_1c = (uint)uVar1;
      local_14 = local_1c;
    }
    else {
      local_1c = 0x8000;
      local_14 = local_1c;
    }
  }
  return local_14;
}

