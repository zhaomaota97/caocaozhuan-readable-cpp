/* Ghidra pseudocode, not original source. Address: 0040d623 */

byte __thiscall FUN_0040d623(void *this,char param_1,char param_2,char param_3)

{
  byte bVar1;
  
  bVar1 = 0;
  while ((bVar1 < 200 &&
         (((*(char *)((int)this + (uint)bVar1 * 3 + 0x13) != param_1 ||
           (*(char *)((int)this + (uint)bVar1 * 3 + 0x14) != param_2)) ||
          (*(char *)((int)this + (uint)bVar1 * 3 + 0x15) != param_3))))) {
    bVar1 = bVar1 + 1;
  }
  return bVar1;
}

