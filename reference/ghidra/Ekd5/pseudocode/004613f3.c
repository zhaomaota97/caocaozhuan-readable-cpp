/* Ghidra pseudocode, not original source. Address: 004613f3 */

void * __thiscall
FUN_004613f3(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  FUN_00461448(this,param_1,param_2,param_3);
  *(undefined4 *)((int)this + 0xc) = param_4;
  *(undefined4 *)((int)this + 0x10) = 0x80;
  *(undefined4 *)((int)this + 0x14) = 0x2ff00ff;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined4 *)((int)this + 0x1c) = 0x2ffff00;
  return this;
}

