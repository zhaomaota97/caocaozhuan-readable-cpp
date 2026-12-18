/* Ghidra pseudocode, not original source. Address: 0042fab0 */

void __thiscall
FUN_0042fab0(void *this,int param_1,int param_2,int param_3,int param_4,int param_5,
            undefined1 param_6,undefined1 param_7)

{
  *(int *)this = param_1 << 3;
  *(int *)((int)this + 4) = param_2;
  *(int *)((int)this + 8) = param_3 << 3;
  *(int *)((int)this + 0xc) = param_4;
  *(int *)((int)this + 0x10) = param_5;
  *(undefined1 *)((int)this + 0x14) = param_6;
  *(undefined1 *)((int)this + 0x15) = param_7;
  return;
}

