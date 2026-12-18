/* Ghidra pseudocode, not original source. Address: 0040c7a9 */

uint __thiscall FUN_0040c7a9(void *this,uint param_1)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 local_8;
  
  local_8 = (int)((uint)*(byte *)((int)this + 0x12) * 300) >> 2;
  if (*(char *)((int)this + 0x12) == -1) {
    local_8 = 0xffff;
  }
  else {
    bVar1 = FUN_0040c74c((uint)this);
    if (CONCAT31(extraout_var,bVar1) != 0) {
      local_8 = local_8 * ((param_1 & 0xff) + 1) >> 1;
    }
  }
  return local_8;
}

