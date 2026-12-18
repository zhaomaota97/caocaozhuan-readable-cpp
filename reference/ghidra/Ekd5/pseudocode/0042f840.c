/* Ghidra pseudocode, not original source. Address: 0042f840 */

void __thiscall FUN_0042f840(void *this,int param_1,int param_2,int param_3,int param_4,int param_5)

{
  *(int *)this = param_1 << 3;
  *(int *)((int)this + 4) = param_2;
  *(int *)((int)this + 8) = param_3;
  *(int *)((int)this + 0xc) = param_4;
  *(int *)((int)this + 0x10) = param_5;
  *(undefined4 *)((int)this + 0x14) = 0;
  return;
}

