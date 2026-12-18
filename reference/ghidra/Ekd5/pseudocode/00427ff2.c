/* Ghidra pseudocode, not original source. Address: 00427ff2 */

void FUN_00427ff2(void)

{
  ushort uVar1;
  ushort uVar2;
  byte *pbVar3;
  ushort uVar4;
  ushort uVar5;
  HGLOBAL local_18;
  ushort *local_10;
  ushort *local_c;
  ushort *local_8;
  
  FUN_00427e77();
  FUN_00427c37();
  FUN_0047d281(0,0x28,0x280,0x1b8);
  uVar5 = DAT_0049cef0;
  local_c = DAT_0049cea4;
  local_18 = (HGLOBAL)0x28;
  local_8 = &DAT_0049f1c0;
  FUN_0047cae3(0);
  FUN_0047d1f1(0,0,0);
  for (uVar4 = 0; uVar4 < 0x32; uVar4 = uVar4 + 1) {
    local_10 = local_c;
    for (uVar2 = 0; uVar2 < 0x50; uVar2 = uVar2 + 1) {
      uVar1 = *local_8;
      local_8 = local_8 + 1;
      if ((uVar1 & 3) != 0) {
        pbVar3 = (byte *)FUN_0047fa40(&DAT_004aab80,(uint)*local_10 << 6,0,4);
        FUN_0047e09b((byte *)(uint)uVar5,local_18,8,8,pbVar3);
      }
      uVar5 = uVar5 + 8;
      local_10 = local_10 + 1;
    }
    local_18 = (HGLOBAL)(uint)(ushort)((short)local_18 + 8);
    local_c = local_c + DAT_0049ceb0;
    uVar5 = DAT_0049cef0;
  }
  FUN_00427a94();
  FUN_0047d281(0,0x28,0x280,0x1b8);
  return;
}

