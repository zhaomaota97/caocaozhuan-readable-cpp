/* Ghidra pseudocode, not original source. Address: 0040d2a9 */

void __thiscall FUN_0040d2a9(void *this,byte param_1)

{
  uint local_8;
  
  if (100 < (uint)*(byte *)((int)this + 0x12) + (uint)param_1) {
    param_1 = FUN_0047fad0(100,*(byte *)((int)this + 0x12));
  }
  for (local_8 = 0; local_8 < 5; local_8 = (uint)(byte)((char)local_8 + 1)) {
    FUN_00476715(*(char *)((int)this + 0x12) + (char)local_8 * (param_1 / 5));
    FUN_00403340(&DAT_004b1b18,3);
    FUN_00476029(&DAT_004b6a98,0,local_8 + 1 & 1);
    FUN_0042c4e0();
  }
  *(byte *)((int)this + 0x12) = *(char *)((int)this + 0x12) + param_1;
  FUN_00476715(*(byte *)((int)this + 0x12));
  FUN_00476029(&DAT_004b6a98,0,0);
  FUN_00403340(&DAT_004b1b18,1);
  FUN_0042c4e0();
  return;
}

