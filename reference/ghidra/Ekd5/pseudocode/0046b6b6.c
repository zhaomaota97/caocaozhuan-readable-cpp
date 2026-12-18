/* Ghidra pseudocode, not original source. Address: 0046b6b6 */

void __thiscall FUN_0046b6b6(void *this,char param_1)

{
  byte bVar1;
  
  bVar1 = param_1 + 0xa9;
  *(char *)((int)this + (uint)bVar1 * 8 + 0x50) = param_1;
  *(byte *)((int)this + (uint)bVar1 * 8 + 0x51) = bVar1;
  *(undefined1 *)((int)this + (uint)bVar1 * 8 + 0x52) = 0;
  *(undefined1 *)((int)this + (uint)bVar1 * 8 + 0x53) = 0;
  *(undefined4 *)((int)this + (uint)bVar1 * 8 + 0x54) = 1;
  FUN_00473080(this,(int)this + (uint)bVar1 * 8 + 0x50);
  return;
}

