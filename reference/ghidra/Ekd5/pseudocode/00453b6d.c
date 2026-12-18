/* Ghidra pseudocode, not original source. Address: 00453b6d */

undefined4 __thiscall FUN_00453b6d(void *this,int param_1,int param_2)

{
  uint local_c;
  uint local_8;
  
  if (*(int *)((int)this + 0x50) != 0) {
    local_c = param_1 / 0x30 & 0xff;
    local_8 = param_2 / 0x30 & 0xff;
    if ((((*(byte *)((int)this + 0x44) <= local_c) &&
         (local_c < (uint)*(byte *)((int)this + 0x44) + (uint)*(byte *)((int)this + 0x46))) &&
        (*(byte *)((int)this + 0x45) <= local_8)) &&
       (local_8 < (uint)*(byte *)((int)this + 0x45) + (uint)*(byte *)((int)this + 0x47))) {
      return 1;
    }
  }
  return 0;
}

