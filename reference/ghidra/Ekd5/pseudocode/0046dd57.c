/* Ghidra pseudocode, not original source. Address: 0046dd57 */

void __thiscall
FUN_0046dd57(void *this,HWND param_1,undefined4 param_2,byte param_3,undefined4 param_4)

{
  *(undefined4 *)((int)this + 0x44) = param_2;
  *(undefined1 *)((int)this + 0x40) = 1;
  *(undefined4 *)((int)this + 0x3c) = param_4;
  *(byte *)((int)this + 0x41) = param_3;
  *(undefined4 *)((int)this + 0x48) = 10;
  *(undefined1 *)((int)this + 0x4c) = 1;
  while (*(uint *)((int)this + 0x48) <= (uint)param_3) {
    *(int *)((int)this + 0x48) = *(int *)((int)this + 0x48) * 10;
    *(char *)((int)this + 0x4c) = *(char *)((int)this + 0x4c) + '\x01';
  }
  FUN_0046dc1c(this,0x140,param_1,(ushort *)0x0,*(undefined4 *)((int)this + 0x3c));
  return;
}

