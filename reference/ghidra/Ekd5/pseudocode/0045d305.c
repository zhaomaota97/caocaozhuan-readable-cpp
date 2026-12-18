/* Ghidra pseudocode, not original source. Address: 0045d305 */

uint __thiscall FUN_0045d305(void *this,uint param_1)

{
  uint local_8;
  
  local_8 = 0;
  while( true ) {
    if (*(uint *)((int)this + 0x108) <= local_8) {
      return 0xff;
    }
    if (param_1 == *(byte *)((int)this + local_8 + 0x28)) break;
    local_8 = local_8 + 1;
  }
  return local_8;
}

