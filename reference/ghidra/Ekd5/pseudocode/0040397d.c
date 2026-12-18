/* Ghidra pseudocode, not original source. Address: 0040397d */

uint __thiscall FUN_0040397d(void *this,uint param_1)

{
  byte bVar1;
  byte bVar2;
  int iVar3;
  uint uVar4;
  int local_10;
  
  bVar1 = FUN_004065d0(*(int *)((int)this + 8));
  iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)*(byte *)((int)this + 1) * 0x24));
  bVar2 = FUN_004065d0((int)(&DAT_004a1b68 + iVar3 * 0x48));
  if (*(int *)((int)this + 0x600) == 0) {
    uVar4 = 0;
  }
  else {
    uVar4 = FUN_004065f0(*(void **)((int)this + 8),0);
    uVar4 = FUN_0040681a(uVar4 & 0xff);
    if ((uVar4 & 0xff) == 0) {
      if ((*(int *)((int)this + (param_1 & 0xff) * 4 + 0x84) == 0) &&
         (*(int *)((int)this + (param_1 & 0xff) * 4 + 0x254) == 0)) {
        local_10 = 1;
      }
      else {
        local_10 = 3;
        if (bVar2 < bVar1) {
          local_10 = 2;
        }
      }
      uVar4 = FUN_004072bd(*(void **)((int)this + 8),this);
      uVar4 = ((uVar4 & 0xff) * local_10) / 10;
    }
    else {
      uVar4 = 0;
    }
  }
  return uVar4;
}

