/* Ghidra pseudocode, not original source. Address: 00425452 */

void __fastcall FUN_00425452(int param_1)

{
  undefined1 uVar1;
  undefined4 uVar2;
  undefined1 *puVar3;
  uint local_18;
  uint uStack_14;
  int local_10;
  int local_c;
  undefined1 local_8;
  
  FUN_0045f710(&uStack_14);
  FUN_0045f710(&local_18);
  local_c = 1;
  do {
    if (*(char *)(param_1 + local_c + 0xd) == -1) {
      return;
    }
    for (local_10 = local_c; 0 < local_10; local_10 = local_10 + -1) {
      puVar3 = (undefined1 *)
               FUN_00403360((int)(&DAT_004b2c50 + (uint)*(byte *)(param_1 + local_10 + 0xc) * 0x24))
      ;
      FUN_004065a0(&uStack_14,puVar3);
      puVar3 = (undefined1 *)
               FUN_00403360((int)(&DAT_004b2c50 + (uint)*(byte *)(param_1 + local_10 + 0xd) * 0x24))
      ;
      FUN_004065a0(&local_18,puVar3);
      if (((uStack_14 >> 8 & 0xff) <= (local_18 >> 8 & 0xff)) &&
         (((local_18 >> 8 & 0xff) != (uStack_14 >> 8 & 0xff) ||
          ((uStack_14 & 0xff) <= (local_18 & 0xff))))) break;
      uVar1 = *(undefined1 *)(param_1 + local_10 + 0xc);
      *(undefined1 *)(param_1 + local_10 + 0xc) = *(undefined1 *)(param_1 + local_10 + 0xd);
      *(undefined1 *)(param_1 + local_10 + 0xd) = uVar1;
      local_8 = *(undefined1 *)(param_1 + local_10 + 0x254);
      *(undefined1 *)(param_1 + local_10 + 0x254) = *(undefined1 *)(param_1 + local_10 + 0x255);
      *(undefined1 *)(param_1 + local_10 + 0x255) = local_8;
      uVar2 = *(undefined4 *)(param_1 + 0x80 + local_10 * 4);
      *(undefined4 *)(param_1 + 0x80 + local_10 * 4) =
           *(undefined4 *)(param_1 + 0x84 + local_10 * 4);
      *(undefined4 *)(param_1 + 0x84 + local_10 * 4) = uVar2;
      uVar2 = *(undefined4 *)(param_1 + 0x2d4 + local_10 * 4);
      *(undefined4 *)(param_1 + 0x2d4 + local_10 * 4) =
           *(undefined4 *)(param_1 + 0x2d8 + local_10 * 4);
      *(undefined4 *)(param_1 + 0x2d8 + local_10 * 4) = uVar2;
    }
    local_c = local_c + 1;
  } while( true );
}

