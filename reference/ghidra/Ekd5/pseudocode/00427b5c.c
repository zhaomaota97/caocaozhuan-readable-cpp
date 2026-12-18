/* Ghidra pseudocode, not original source. Address: 00427b5c */

void FUN_00427b5c(void)

{
  ushort uVar1;
  ushort uVar2;
  short sVar3;
  short local_18;
  short local_14;
  short local_8;
  
  local_18 = 0;
  sVar3 = 2;
  local_14 = 0;
  for (uVar1 = 0; uVar1 < 100; uVar1 = uVar1 + 1) {
    local_8 = local_18;
    for (uVar2 = 0; uVar2 < 100; uVar2 = uVar2 + 1) {
      *(short *)(&DAT_00498080 + ((uint)uVar1 * 100 + (uint)uVar2) * 2) = local_8;
      local_14 = local_14 + 1;
      local_8 = local_8 + local_14;
    }
    local_18 = local_18 + sVar3;
    local_14 = sVar3 + -1;
    sVar3 = sVar3 + 1;
  }
  return;
}

