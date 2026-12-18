/* Ghidra pseudocode, not original source. Address: 00402221 */

void __thiscall FUN_00402221(void *this,uint param_1)

{
  FUN_0047e251(*(int *)((int)this + (param_1 & 0xff) * 8 + 0x6bc),
               *(int *)((int)this + (param_1 & 0xff) * 8 + 0x6c0),*(uint *)((int)this + 8),
               *(int *)((int)this + 0xc),*(char **)((int)this + (param_1 & 0xff) * 4 + 0xc2c));
  return;
}

