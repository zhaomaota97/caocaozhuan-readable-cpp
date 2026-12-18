/* Ghidra pseudocode, not original source. Address: 00438965 */

undefined4 __fastcall FUN_00438965(int *param_1,undefined4 param_2,byte *param_3)

{
  byte bVar1;
  uint uVar2;
  byte *pbVar3;
  byte *local_14;
  uint local_10;
  
  uVar2 = FUN_0043f8be(param_1,param_2);
  local_10 = 0;
  local_10._0_1_ = 0;
  DAT_004b2c30 = 0xff;
  bVar1 = FUN_00436586(param_1,param_3,uVar2,0x80,'\0');
  pbVar3 = (byte *)(uint)bVar1;
  if ((byte *)(uint)bVar1 != (byte *)0xff) {
    for (local_14 = &DAT_004ac748; pbVar3 = local_14, *local_14 != 0xff; local_14 = local_14 + 1) {
      pbVar3 = (byte *)0x0;
      if (0x72 < *local_14) break;
      uVar2 = FUN_00438a20(param_1,*local_14,
                           CONCAT22((short)((uint)local_14 >> 0x10),*(undefined2 *)param_3));
      if (local_10 < (uVar2 & 0xff)) {
        local_10 = uVar2 & 0xff;
        DAT_004b2c30 = *local_14;
      }
    }
  }
  return CONCAT31((int3)((uint)pbVar3 >> 8),(undefined1)local_10);
}

