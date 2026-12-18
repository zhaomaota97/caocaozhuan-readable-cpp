/* Ghidra pseudocode, not original source. Address: 0042f190 */

void __cdecl FUN_0042f190(undefined4 *param_1)

{
  byte bVar1;
  byte *pbVar2;
  uint uVar3;
  int iVar4;
  byte *local_44;
  char local_40 [40];
  undefined1 local_18;
  undefined3 uStack_17;
  uint local_14;
  byte *local_10;
  uint *local_c;
  uint local_8;
  
  local_10 = &DAT_004b1a18;
  local_44 = (byte *)*param_1;
  local_c = param_1 + 1;
  while (*local_44 != 0) {
    if (*local_44 < 0x80) {
      if (*local_44 == 0x25) {
        pbVar2 = local_44 + 1;
        if ((*pbVar2 < 0x31) || (0x38 < *pbVar2)) {
          local_8 = 0;
          local_44 = pbVar2;
        }
        else {
          local_8 = *pbVar2 - 0x30;
          local_44 = local_44 + 2;
        }
        bVar1 = *local_44;
        if (bVar1 == 0x73) {
          *local_10 = 0;
          FUN_0047fca0((char *)local_10,(char *)*local_c);
          uVar3 = FUN_0047fc5a((char *)*local_c);
          _local_18 = CONCAT31(uStack_17,(char)uVar3);
          local_10 = local_10 + (uVar3 & 0xff);
          if ((uVar3 & 0xff) < local_8) {
            for (local_14 = 0; local_14 < local_8 - (uVar3 & 0xff); local_14 = local_14 + 1) {
              *local_10 = 0x20;
              local_10 = local_10 + 1;
            }
          }
          local_c = local_c + 1;
        }
        else if ((bVar1 == 0x75) || (bVar1 == 0x77)) {
          local_40[0] = '\0';
          if (*local_44 == 0x75) {
            FUN_0042f090(local_40,*local_c);
          }
          else {
            local_8 = local_8 << 1;
            FUN_0047fd13((undefined4 *)local_40,0x14,0);
            FUN_0042f114(local_40,*local_c);
          }
          uVar3 = FUN_0047fc5a(local_40);
          _local_18 = CONCAT31(uStack_17,(char)uVar3);
          if ((uVar3 & 0xff) < local_8) {
            for (bVar1 = 0; (uint)bVar1 < local_8 - (uVar3 & 0xff); bVar1 = bVar1 + 1) {
              *local_10 = 0x20;
              local_10 = local_10 + 1;
            }
          }
          *local_10 = 0;
          FUN_0047fc7d((char *)local_10,local_40);
          iVar4 = FUN_0047fc5a(local_40);
          local_10 = local_10 + iVar4;
          local_c = local_c + 1;
        }
      }
      else {
        *local_10 = *local_44;
        local_10 = local_10 + 1;
      }
      local_44 = local_44 + 1;
    }
    else {
      *local_10 = *local_44;
      local_10[1] = local_44[1];
      local_10 = local_10 + 2;
      local_44 = local_44 + 2;
    }
  }
  *local_10 = 0;
  return;
}

