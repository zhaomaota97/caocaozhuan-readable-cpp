/* Ghidra pseudocode, not original source. Address: 00407d78 */

void __thiscall
FUN_00407d78(void *this,uint param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x2e) = param_2;
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x2f) = param_3;
  *(undefined1 *)((int)this + (param_1 & 0xff) * 3 + 0x30) = param_4;
  return;
}

