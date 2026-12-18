/* Ghidra pseudocode, not original source. Address: 00432aa1 */

byte __thiscall FUN_00432aa1(void *this,int param_1)

{
  byte bVar1;
  byte bVar2;
  byte local_c;
  
  local_c = 0xff;
  bVar2 = 0;
  while ((bVar1 = local_c, bVar2 < 8 &&
         (bVar1 = bVar2, *(int *)((int)this + (uint)bVar2 * 0xc) != param_1))) {
    bVar2 = bVar2 + 1;
  }
  local_c = bVar1;
  return local_c;
}

