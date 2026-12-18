/* Ghidra pseudocode, not original source. Address: 004031e8 */

undefined4 __thiscall FUN_004031e8(void *this,byte param_1)

{
  undefined4 local_c;
  
  if (param_1 < *(byte *)this) {
    if (((param_1 == 0) && (*(char *)(*(int *)((int)this + 0x14) + 0x10) != '\x02')) ||
       (*(char *)(*(int *)((int)this + (uint)param_1 * 4 + 0x14) + 0x10) == '\x03')) {
      local_c = 1;
    }
    else {
      local_c = 0;
    }
  }
  else {
    local_c = 0;
  }
  return local_c;
}

