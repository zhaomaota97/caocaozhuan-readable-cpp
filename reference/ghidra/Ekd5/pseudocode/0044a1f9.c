/* Ghidra pseudocode, not original source. Address: 0044a1f9 */

undefined4 __thiscall FUN_0044a1f9(void *this,byte param_1)

{
  uint uVar1;
  byte bVar2;
  
  if (param_1 < 2) {
    bVar2 = 0;
    while ((bVar2 < 6 &&
           ((&DAT_0048e100)[(uint)bVar2 + (uint)*(byte *)((int)this + 0x11) * 6] != param_1))) {
      bVar2 = bVar2 + 1;
    }
    uVar1 = 0;
  }
  else {
    for (bVar2 = 6; uVar1 = 0, bVar2 != 0; bVar2 = bVar2 - 1) {
      uVar1 = (uint)bVar2;
      if ((((&DAT_0048e0ff)[uVar1 + (uint)*(byte *)((int)this + 0x11) * 6] == '\x02') ||
          (uVar1 = (uint)*(byte *)((int)this + 0x11) * 6, (&DAT_0048e0ff)[bVar2 + uVar1] == '\x03'))
         || (uVar1 = (uint)(byte)(&DAT_0048e0ff)
                                 [(uint)bVar2 + (uint)*(byte *)((int)this + 0x11) * 6], uVar1 == 4))
      {
        bVar2 = bVar2 - 1;
        break;
      }
    }
  }
  return CONCAT31((int3)(uVar1 >> 8),bVar2);
}

