/* Ghidra pseudocode, not original source. Address: 00429d71 */

void FUN_00429d71(void)

{
  bool bVar1;
  undefined2 uVar2;
  ushort uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined3 extraout_var;
  undefined2 extraout_var_00;
  undefined2 extraout_var_01;
  uint local_28;
  short local_24;
  short local_20;
  ushort local_1c;
  undefined2 uStack_1a;
  undefined2 local_18;
  undefined2 local_14;
  undefined2 uStack_12;
  uint local_10;
  uint local_c;
  void *local_8;
  
  uVar4 = FUN_0047eb97();
  FUN_0047fb05(uVar4);
  DAT_004a1108 = 0;
  DAT_00498078 = 0xffff;
  uVar5 = FUN_00425c26(0x497fb0);
  local_24 = (short)uVar5;
  uVar5 = FUN_00425c37(0x497fb0);
  bVar1 = FUN_0041a0a4((int *)&DAT_00496f38);
  if ((CONCAT31(extraout_var,bVar1) == 0) && (DAT_00498074 != 0)) {
    local_10 = CONCAT22(local_10._2_2_,DAT_00498074);
    while ((local_10 & 0xffff) != 0) {
      local_8 = *(void **)(&DAT_0049efbc + (local_10 & 0xffff) * 4);
      local_18 = FUN_00418e50((int)local_8);
      uVar2 = FUN_0042ac90((int)local_8);
      uVar4 = FUN_004268aa(CONCAT22(extraout_var_00,uVar2));
      if (((uVar4 & 0xffff) != 0x3000) &&
         ((FUN_0042ae90(local_8,(undefined2 *)&local_28,(undefined2 *)&local_c),
          (local_28 & 0xffff) != 0xffff || ((local_c & 0xffff) != 0xffff)))) {
        _local_14 = CONCAT22(uStack_12,0x30);
        _local_1c = CONCAT22(uStack_1a,0x40);
        if (((short)local_28 <= local_24) &&
           (((local_24 <= (short)((short)local_28 + 0x30) && ((short)local_c <= (short)uVar5)) &&
            ((int)(short)uVar5 <= (short)local_c + 0x40)))) {
          local_20 = FUN_0042ac90((int)local_8);
          uVar3 = FUN_0042896a(local_20);
          _local_1c = CONCAT22(uStack_1a,uVar3);
          if (uVar3 == 0xffff) {
            return;
          }
          DAT_004a1108 = FUN_00426923(CONCAT22(extraout_var_01,local_20));
          DAT_00498078 = local_1c;
          return;
        }
      }
      local_10 = CONCAT22(local_10._2_2_,(short)local_10 + -1);
    }
  }
  return;
}

