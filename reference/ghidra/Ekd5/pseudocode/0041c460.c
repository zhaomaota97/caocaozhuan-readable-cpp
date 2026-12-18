/* Ghidra pseudocode, not original source. Address: 0041c460 */

undefined4 __thiscall FUN_0041c460(void *this,int param_1)

{
  undefined4 local_c;
  
  if (((param_1 < 0) || (*(int *)((int)this + param_1 * 4 + 0x50) < 1)) &&
     (*(int *)((int)this + 0x26c) == 0)) {
    local_c = 0;
  }
  else {
    local_c = 1;
  }
  return local_c;
}

