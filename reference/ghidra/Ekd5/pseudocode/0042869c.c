/* Ghidra pseudocode, not original source. Address: 0042869c */

uint __cdecl FUN_0042869c(void *param_1,short param_2,uint param_3)

{
  short sVar1;
  short sVar2;
  ushort uVar3;
  uint uVar4;
  undefined4 uVar5;
  undefined2 uVar6;
  byte local_28;
  ushort local_18 [2];
  ushort local_14 [2];
  uint local_10;
  undefined4 local_c;
  byte *local_8;
  
  local_14[0] = FUN_0042aa20((int)param_1);
  local_18[0] = FUN_0042add0((int)param_1);
  uVar4 = FUN_004284c5();
  if ((uVar4 & 0xffff) == 0xffff) {
    uVar4 = 0xffff;
  }
  else {
    FUN_0042aef0(param_1,(short)uVar4);
    uVar6 = (undefined2)((uVar4 & 0xffff) << 10);
    local_10 = CONCAT22(local_10._2_2_,uVar6);
    FUN_0042af10(param_1,uVar6);
    local_8 = (byte *)FUN_0047fa40(&DAT_004ae4c8,local_10 & 0xffff,0,4);
    sVar1 = FUN_0042acf0((int)param_1);
    sVar2 = FUN_0042ad10((int)param_1);
    uVar5 = FUN_0042855f(local_14[0],local_18[0],DAT_0049cee8,DAT_0049ceec);
    DAT_00498058 = (ushort)uVar5;
    local_c = (uint)local_c._2_2_ << 0x10;
    while( true ) {
      uVar3 = FUN_0042836e(local_14[0],local_18[0],sVar1,sVar2);
      if (uVar3 == 0xffff) break;
      local_28 = (byte)uVar3;
      DAT_00498058 = uVar3;
      *local_8 = local_28;
      uVar4 = (uint)local_8 >> 0x10;
      local_8 = local_8 + 1;
      FUN_004281c7((short *)local_14,(short *)local_18,sVar1,sVar2,CONCAT22((short)uVar4,uVar3));
      local_c = CONCAT22(local_c._2_2_,(short)local_c + 1);
    }
    if (param_2 == -1) {
      if ((param_3 & 0xffff) != 0) {
        if ((local_c & 0xffff) < (param_3 & 0xffff)) {
          param_3 = local_c & 0xffff;
        }
        local_8 = local_8 + -(param_3 & 0xffff);
      }
    }
    else {
      *local_8 = (byte)param_2 | 0x10;
      local_8 = local_8 + 1;
    }
    *local_8 = 0xef;
    uVar4 = (uint)local_8 & 0xffff0000;
  }
  return uVar4;
}

