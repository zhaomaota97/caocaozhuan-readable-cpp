/* Ghidra pseudocode, not original source. Address: 004073b8 */

undefined1 __thiscall FUN_004073b8(void *this,byte param_1,int param_2)

{
  bool bVar1;
  ushort uVar2;
  undefined2 extraout_var_00;
  uint uVar3;
  undefined3 extraout_var;
  byte bVar4;
  int local_18;
  uint local_8;
  
  uVar2 = FUN_00409500(this);
  if (0x32 - param_1 < (uint)*(byte *)((int)this + 0x2c)) {
    param_1 = 0x32 - *(char *)((int)this + 0x2c);
  }
  for (bVar4 = 0; bVar4 < 7; bVar4 = bVar4 + 1) {
    local_8 = FUN_004095a0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,(uint)bVar4);
    local_8 = local_8 & 0xff;
    if (bVar4 < 5) {
      uVar3 = FUN_004072fc(this,(uint)bVar4);
      local_8 = local_8 + (uVar3 & 0xff) >> 1;
    }
    if (local_8 != 0) {
      for (local_18 = 0; local_18 < (int)(uint)param_1; local_18 = local_18 + 1) {
        FUN_00406e17(this,bVar4,local_8);
      }
    }
  }
  *(byte *)((int)this + 0x2c) = *(char *)((int)this + 0x2c) + param_1;
  if (0x31 < *(byte *)((int)this + 0x2c)) {
    *(undefined1 *)((int)this + 0x2d) = 0xff;
  }
  if (param_2 != 0) {
    bVar1 = FUN_0040b922();
    if (CONCAT31(extraout_var,bVar1) != 0) {
      FUN_0045778f(CONCAT22(extraout_var_00,uVar2),'\v',0,0);
    }
    FUN_0047467a(&DAT_004b69b0,0xb,1);
    FUN_0042f699(2);
    for (bVar4 = 0; bVar4 < 0x44; bVar4 = bVar4 + 1) {
      uVar3 = FUN_00409580(&DAT_004af4c0 + (uint)bVar4 * 0x46,(uint)*(byte *)((int)this + 0x2b));
      if ((uVar3 & 0xff) == (uint)*(byte *)((int)this + 0x2c)) {
        FUN_0045f710(&DAT_004af4c0 + (uint)bVar4 * 0x46);
        FUN_0042f699(2);
      }
    }
  }
  return *(undefined1 *)((int)this + 0x2c);
}

