/* Ghidra pseudocode, not original source. Address: 0042836e */

ushort __cdecl FUN_0042836e(ushort param_1,ushort param_2,short param_3,short param_4)

{
  ushort uVar1;
  ushort uVar2;
  uint uVar3;
  ushort uVar4;
  ushort uVar5;
  uint local_1c;
  int local_18;
  uint local_14;
  int local_10;
  ushort local_c;
  ushort *local_8;
  
  local_18 = FUN_0047fa40(&DAT_004aab68,0,0,4);
  local_10 = local_18;
  uVar2 = FUN_00426bb6(2);
  uVar1 = *(ushort *)(local_10 + (uint)param_2 * (uint)uVar2 * 2 + (uint)param_1 * 2);
  if (uVar1 == 0) {
    local_c = 0xffff;
  }
  else {
    local_c = 0xffff;
    for (uVar5 = 0; uVar5 < 4; uVar5 = uVar5 + 1) {
      uVar4 = DAT_00498058 + uVar5 & 3;
      local_14 = CONCAT22(local_14._2_2_,param_1);
      local_1c = CONCAT22(local_1c._2_2_,param_2);
      uVar3 = FUN_0042830a((ushort *)&local_14,(ushort *)&local_1c,param_3,param_4,uVar4);
      if (((uVar3 & 0xffff) != 0xffff) &&
         (local_8 = (ushort *)
                    (local_10 + (local_1c & 0xffff) * (uint)uVar2 * 2 + (local_14 & 0xffff) * 2),
         *local_8 < uVar1)) {
        uVar1 = *local_8;
        local_c = uVar4;
      }
    }
  }
  return local_c;
}

