/* Ghidra pseudocode, not original source. Address: 0044f7f0 */

undefined4 __thiscall FUN_0044f7f0(void *this,ushort param_1)

{
  undefined4 local_c;
  
  if (((*(ushort *)this & 1) == 0) || (param_1 != *(ushort *)((int)this + 2))) {
    local_c = 0;
  }
  else {
    local_c = 1;
  }
  return local_c;
}

