/* Ghidra pseudocode, not original source. Address: 0040aa39 */

undefined4 __thiscall FUN_0040aa39(void *this,uint param_1,int param_2)

{
  int iVar1;
  uint uVar2;
  char cVar3;
  uint uVar4;
  char cVar5;
  byte local_3c;
  byte local_38;
  byte local_34;
  int local_24;
  byte *local_20;
  uint local_14;
  uint local_10;
  uint local_c;
  uint local_8;
  
  FUN_0047e9f1(0x12,1,(byte *)&local_14);
  if ((param_1 & 0x1000000) == 0x1000000) {
    cVar3 = (&DAT_00497770)[(param_1 & 0xff) * 3] << 4;
    cVar5 = (&DAT_00497772)[(param_1 & 0xff) * 3] << 4;
    param_1._0_1_ = (&DAT_00497771)[(param_1 & 0xff) * 3] << 4;
  }
  else {
    cVar5 = (char)(param_1 >> 8);
    cVar3 = (char)(param_1 >> 0x10);
  }
  local_8 = CONCAT31(local_8._1_3_,cVar3);
  local_c = CONCAT31(local_c._1_3_,(char)param_1);
  local_10 = CONCAT31(local_10._1_3_,cVar5);
  iVar1 = FUN_004096a0((HDC)0x0);
  if ((iVar1 < 9) || (*(int *)((int)this + 0x18) == 0)) {
    if (0xe < (local_14 & 0xff)) {
      FUN_004306aa(*(byte **)((int)this + 4),0x30,0x30,(byte)local_c,(byte)local_10,(byte)local_8,
                   0x16,param_2);
      return 1;
    }
  }
  else {
    iVar1 = *(int *)this;
    local_20 = (byte *)(iVar1 + 0x28);
    uVar4 = (uint)*(byte *)(iVar1 + 0x82) + (uint)*(byte *)(iVar1 + 0x81) +
            (uint)*(byte *)(iVar1 + 0x80);
    if (uVar4 != 0) {
      uVar2 = FUN_00409eec(this);
      for (local_24 = 0; local_24 < (int)(uVar2 & 0xffff); local_24 = local_24 + 1) {
        iVar1 = (uint)local_20[2] + (uint)local_20[1] + (uint)*local_20;
        if (((local_c & 0xff) * iVar1) / uVar4 < 0x100) {
          local_34 = (byte)(((local_c & 0xff) * iVar1) / uVar4);
        }
        else {
          local_34 = 0xff;
        }
        local_20[2] = local_34;
        if (((local_10 & 0xff) * iVar1) / uVar4 < 0x100) {
          local_38 = (byte)(((local_10 & 0xff) * iVar1) / uVar4);
        }
        else {
          local_38 = 0xff;
        }
        local_20[1] = local_38;
        if (((local_8 & 0xff) * iVar1) / uVar4 < 0x100) {
          local_3c = (byte)(((local_8 & 0xff) * iVar1) / uVar4);
        }
        else {
          local_3c = 0xff;
        }
        *local_20 = local_3c;
        local_20 = local_20 + 4;
      }
      return 1;
    }
  }
  return 0;
}

