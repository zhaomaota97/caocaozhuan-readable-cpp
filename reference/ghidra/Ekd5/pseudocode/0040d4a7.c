/* Ghidra pseudocode, not original source. Address: 0040d4a7 */

void __thiscall
FUN_0040d4a7(void *this,uint param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x13) = param_2;
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x14) = param_3;
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x15) = param_4;
  return;
}

