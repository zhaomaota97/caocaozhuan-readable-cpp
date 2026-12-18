/* Ghidra pseudocode, not original source. Address: 0040e1a0 */

void __thiscall FUN_0040e1a0(void *this,uint param_1)

{
  undefined4 local_c;
  
  if (param_1 < 1000000) {
    local_c = param_1;
  }
  else {
    local_c = 999999;
  }
  *(uint *)((int)this + 0xc) = local_c;
  return;
}

