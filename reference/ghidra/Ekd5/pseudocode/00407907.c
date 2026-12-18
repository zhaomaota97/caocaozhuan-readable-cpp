/* Ghidra pseudocode, not original source. Address: 00407907 */

uint __thiscall FUN_00407907(void *this,byte param_1)

{
  byte bVar1;
  uint uVar2;
  
  if (param_1 == 0xff) {
    uVar2 = 1;
  }
  else {
    uVar2 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)param_1 * 0x19));
    if ((uVar2 & 0xff) == 3) {
      uVar2 = 0;
    }
    else {
      uVar2 = FUN_0040c6ea((uint)(&DAT_004a1140 + (uint)param_1 * 0x19));
      if ((uVar2 & 0xff) == 2) {
        bVar1 = FUN_0041ddf0((int)(&DAT_004a1140 + (uint)param_1 * 0x19));
        if ((bVar1 != 0xff) && (uVar2 = FUN_004077d0((int)this), (uint)bVar1 != (uVar2 & 0xff))) {
          return 0;
        }
        uVar2 = 1;
      }
      else {
        bVar1 = FUN_00409540((int)(&DAT_004a1140 + (uint)param_1 * 0x19));
        uVar2 = FUN_004095c0(&DAT_004abfa0 + (uint)*(byte *)((int)this + 0x2b) * 0x1b,(uint)bVar1);
        uVar2 = uVar2 & 0xff;
      }
    }
  }
  return uVar2;
}

