/* Ghidra pseudocode, not original source. Address: 0040208b */

int __thiscall FUN_0040208b(void *this,byte param_1,int param_2)

{
  uint local_c;
  int local_8;
  
  local_8 = 0;
  FUN_0047d1f1(0,0,0);
  if ((((param_1 == 0) || (*(char *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 0x10) != '\0')
       ) || (*(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 8) !=
             *(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x10) + 8))) ||
     (*(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 0xc) !=
      *(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x10) + 0xc))) {
    local_8 = 1;
  }
  FUN_0041e5db();
  local_c = (uint)*(byte *)((int)this + 0x2a4);
  while (local_c = local_c - 1, -1 < (int)local_c) {
    if ((local_8 != 0) || (*(int *)((int)this + local_c * 4 + 0xa5c) != 0)) {
      if (param_2 == 0) {
        FUN_0047e09b(*(byte **)((int)this + local_c * 8 + 0x6bc),
                     *(HGLOBAL *)((int)this + local_c * 8 + 0x6c0),*(uint *)((int)this + 8),
                     *(int *)((int)this + 0xc),*(byte **)((int)this + local_c * 4 + 0xc2c));
      }
      if (local_8 != 0) {
        *(int *)((int)this + local_c * 8 + 0x6bc) =
             *(int *)((int)this + local_c * 8 + 0x31c) +
             *(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 8);
        *(int *)((int)this + local_c * 8 + 0x6c0) =
             *(int *)((int)this + local_c * 8 + 800) +
             *(int *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 0xc);
      }
    }
  }
  FUN_0041e5f6();
  return local_8;
}

