/* Ghidra pseudocode, not original source. Address: 00442613 */

void __thiscall FUN_00442613(void *this,undefined1 param_1)

{
  *(undefined4 *)this = 0xffff;
  *(undefined1 *)((int)this + 4) = param_1;
  *(undefined1 *)((int)this + 6) = 0xff;
  *(undefined1 *)((int)this + 7) = 0xff;
  *(undefined1 *)((int)this + 8) = 0xff;
  *(undefined1 *)((int)this + 0xe) = 0;
  FUN_00443120(this,0);
  *(undefined1 *)((int)this + 0xd) = 0;
  FUN_00418cb0(this,1);
  return;
}

