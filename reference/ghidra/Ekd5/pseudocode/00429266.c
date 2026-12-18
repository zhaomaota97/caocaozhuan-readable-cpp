/* Ghidra pseudocode, not original source. Address: 00429266 */

undefined4 __cdecl
FUN_00429266(uint param_1,uint param_2,short param_3,short param_4,uint param_5,uint param_6,
            uint param_7,int param_8)

{
  ushort uVar1;
  ushort uVar2;
  ushort uVar3;
  ushort *puVar4;
  ushort uVar5;
  ushort uVar6;
  undefined4 uVar7;
  int iVar8;
  uint uVar9;
  ushort uVar10;
  ushort *local_3c;
  ushort *local_38;
  uint local_28;
  undefined2 *local_24;
  uint local_20;
  undefined2 *local_1c;
  ushort *local_18;
  ushort *local_14;
  undefined2 local_10;
  undefined2 uStack_e;
  ushort *local_c;
  ushort *local_8;
  
  local_24 = (undefined2 *)FUN_0047fa40(&DAT_004aab68,0,0,4);
  local_1c = local_24;
  FUN_00426a71(local_24,20000,0xfefe);
  local_14 = local_24 + 20000;
  local_3c = local_24 + 0x4e21;
  local_c = local_14;
  uVar5 = FUN_00426bb6(2);
  DAT_0049ceec = (short)param_6;
  DAT_0049cee8 = (short)param_5;
  *local_14 = DAT_0049ceec * uVar5 + DAT_0049cee8;
  local_1c[*local_14] = 0;
  if ((((param_7 & 1) == 0) || ((param_5 & 0xffff) != (param_1 & 0xffff))) ||
     ((param_6 & 0xffff) != (param_2 & 0xffff))) {
    while (local_14 != local_3c) {
      uVar1 = *local_14;
      uVar2 = *local_14;
      _local_10 = CONCAT22(uStack_e,local_1c[*local_14]);
      for (uVar6 = 0; uVar6 < 4; uVar6 = uVar6 + 1) {
        local_20 = CONCAT22(local_20._2_2_,
                            (short)((ulonglong)uVar1 % (ulonglong)(longlong)(int)(uint)uVar5));
        local_28 = CONCAT22(local_28._2_2_,
                            (short)((ulonglong)uVar2 / (ulonglong)(longlong)(int)(uint)uVar5));
        iVar8 = FUN_004281c7((short *)&local_20,(short *)&local_28,param_3,param_4,(uint)uVar6);
        if (iVar8 == 1) {
          if ((((param_7 & 1) != 0) && ((local_20 & 0xffff) == (param_1 & 0xffff))) &&
             ((local_28 & 0xffff) == (param_2 & 0xffff))) {
            return 1;
          }
          uVar3 = (ushort)local_28;
          uVar10 = uVar3 * uVar5 + (ushort)local_20;
          local_8 = local_1c + uVar10;
          if (*local_8 == 0xfefe) {
            uVar9 = FUN_004295a6((void *)CONCAT22((short)((uint)param_8 >> 0x10),uVar3),
                                 (ushort)local_20,uVar3,param_3,param_4,param_8);
            if ((uVar9 & 0xffff) == 0xffff) {
              *local_8 = *local_8 + 1;
            }
            else {
              *local_8 = (short)uVar9 + (short)_local_10;
              puVar4 = local_3c;
              do {
                local_18 = puVar4;
                local_38 = local_18 + -1;
                if (local_38 < local_c) {
                  local_38 = local_c + 9999;
                }
                *local_18 = *local_38;
                puVar4 = local_38;
              } while (*local_8 < (ushort)local_1c[*local_38]);
              *local_18 = uVar10;
              local_3c = local_3c + 1;
              if (local_c + 10000 <= local_3c) {
                local_3c = local_c;
              }
            }
          }
        }
      }
      local_14 = local_14 + 1;
      if (local_c + 10000 <= local_14) {
        local_14 = local_c;
      }
    }
    uVar7 = 0;
  }
  else {
    uVar7 = 1;
  }
  return uVar7;
}

