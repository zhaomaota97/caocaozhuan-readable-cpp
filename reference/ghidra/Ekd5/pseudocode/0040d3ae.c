/* Ghidra pseudocode, not original source. Address: 0040d3ae */

void __thiscall FUN_0040d3ae(void *this,byte param_1)

{
  uint local_c;
  
  if ((int)((uint)*(byte *)((int)this + 0x12) - (uint)param_1) < 0) {
    param_1 = *(byte *)((int)this + 0x12);
  }
  for (local_c = 0; local_c < 5; local_c = (uint)(byte)((char)local_c + 1)) {
    FUN_00476715(*(char *)((int)this + 0x12) - (char)local_c * (param_1 / 5));
    FUN_00403340(&DAT_004b1b18,3);
    FUN_00476029(&DAT_004b6a98,1,local_c + 1 & 1);
    FUN_0042c4e0();
  }
  *(byte *)((int)this + 0x12) = *(char *)((int)this + 0x12) - param_1;
  FUN_00476715(*(byte *)((int)this + 0x12));
  FUN_00476029(&DAT_004b6a98,1,0);
  FUN_00403340(&DAT_004b1b18,1);
  FUN_0042c4e0();
  return;
}

