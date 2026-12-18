/* Ghidra pseudocode, not original source. Address: 004025ae */

void __thiscall FUN_004025ae(void *this,int param_1)

{
  if (param_1 != 0) {
    FUN_0040284f((int)this);
  }
  _memset((void *)((int)this + 0x1c),0,0x14);
  _memset((void *)((int)this + 0x30),0,0x14);
  FUN_004036a0(this,0);
  *(undefined4 *)((int)this + 0x44) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  *(undefined4 *)((int)this + 0x4c) = 0;
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined4 *)((int)this + 0x54) = 0;
  *(undefined4 *)((int)this + 0x18) = 0;
  *(undefined1 *)((int)this + 0x58) = 0;
  if (*(int *)((int)this + 0xc) != 0) {
    if (*(void **)((int)this + 0xc) != (void *)0x0) {
      FUN_004032f0(*(void **)((int)this + 0xc),1);
    }
    *(undefined4 *)((int)this + 0xc) = 0;
  }
  FUN_004192c5((int *)((int)this + 8));
  *(undefined4 *)((int)this + 0x5c) = 0xfffffc18;
  *(undefined4 *)((int)this + 0x60) = 0xfffffc18;
  return;
}

