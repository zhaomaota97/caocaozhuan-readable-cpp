/* Ghidra pseudocode, not original source. Address: 004262a2 */

void __thiscall FUN_004262a2(void *this,undefined4 param_1,int param_2)

{
  if (param_2 < 0x18) {
    *(int *)((int)this + 0xc) = param_2;
  }
  else {
    *(undefined4 *)((int)this + 0xc) = 0xc;
  }
  *(undefined4 *)this = param_1;
  return;
}

