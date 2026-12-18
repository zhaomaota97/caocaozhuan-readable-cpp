/* Ghidra pseudocode, not original source. Address: 00413661 */

undefined4 __cdecl FUN_00413661(void *param_1)

{
  bool bVar1;
  char cVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  int iVar4;
  undefined3 extraout_var_00;
  uint uVar5;
  undefined3 extraout_var_01;
  byte local_424 [4];
  uint local_420;
  uint local_41c;
  uint local_418;
  ushort local_414 [514];
  uint local_10;
  byte *local_c;
  byte *local_8;
  
  local_418 = CONCAT22(local_418._2_2_,0xffff);
  local_c = (byte *)FUN_004183f7(param_1,5);
  local_8 = local_c;
  if (local_c == (byte *)0x80000000) {
    uVar3 = 5;
  }
  else {
    do {
      local_10 = 0;
      if (*local_8 == 0x26) {
        local_8 = local_8 + 1;
        bVar1 = FUN_0040b922();
        if ((CONCAT31(extraout_var,bVar1) == 0) || (*local_8 != 10)) {
          bVar1 = FUN_0040b922();
          if ((CONCAT31(extraout_var_00,bVar1) == 0) || ((*local_8 < 0x30 || (0x39 < *local_8)))) {
            for (; *local_8 != 10; local_8 = local_8 + 1) {
              *(byte *)((int)local_414 + local_10) = *local_8;
              local_10 = local_10 + 1;
              if (0x400 < local_10) break;
            }
            local_8 = local_8 + 1;
            *(undefined1 *)((int)local_414 + local_10) = 0;
            uVar5 = FUN_0041eec0((byte *)local_414);
            local_418 = CONCAT22(local_418._2_2_,(short)uVar5);
          }
          else {
            local_41c = 0;
            for (; (local_41c < 2 && (*local_8 != 10)); local_8 = local_8 + 1) {
              local_424[local_41c] = *local_8;
              local_424[local_41c + 1] = 0;
              local_41c = local_41c + 1;
            }
            uVar5 = FUN_0047fb4c(local_424);
            local_420 = CONCAT31(local_420._1_3_,(char)uVar5);
            cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uVar5 & 0xff) * 0x24));
            if (cVar2 != '\x02') {
              return 1;
            }
            uVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (local_420 & 0xff) * 0x24));
            local_418 = CONCAT22(local_418._2_2_,(short)uVar3);
            local_8 = local_8 + 1;
          }
        }
        else {
          iVar4 = FUN_0045602b((int *)&DAT_004b5df0);
          local_418 = CONCAT22(local_418._2_2_,(short)iVar4);
          local_8 = local_8 + 1;
        }
      }
      FUN_004179a5((byte *)local_414,local_8);
      bVar1 = FUN_0040b922();
      if ((CONCAT31(extraout_var_01,bVar1) == 0) || ((local_418 & 0xffff) == 0xffff)) {
        FUN_0042d5f1(local_414,local_418 & 0xffff,0x20);
      }
      else {
        FUN_0045965d(local_414,local_418 & 0xffff);
      }
      for (; *local_8 != 0; local_8 = local_8 + 1) {
        if ((*local_8 == 10) && (local_8[1] == 0x26)) {
          local_8 = local_8 + 1;
          break;
        }
      }
    } while (*local_8 == 0x26);
    uVar3 = 1;
  }
  return uVar3;
}

