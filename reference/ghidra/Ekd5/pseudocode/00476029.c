/* Ghidra pseudocode, not original source. Address: 00476029 */

void __thiscall FUN_00476029(void *this,int param_1,int param_2)

{
  undefined4 local_8;
  
  if (param_1 == 0) {
    local_8 = (void *)((int)this + 0xb4);
  }
  else {
    local_8 = (void *)((int)this + 0xe0);
  }
  FUN_00463183(local_8,param_2);
  return;
}

