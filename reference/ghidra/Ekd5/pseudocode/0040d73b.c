/* Ghidra pseudocode, not original source. Address: 0040d73b */

char __thiscall FUN_0040d73b(void *this,char param_1)

{
  byte bVar1;
  char local_8;
  
  local_8 = '\0';
  for (bVar1 = 0; bVar1 < 200; bVar1 = bVar1 + 1) {
    if (*(char *)((int)this + (uint)bVar1 * 3 + 0x13) == param_1) {
      local_8 = local_8 + '\x01';
    }
  }
  return local_8;
}

