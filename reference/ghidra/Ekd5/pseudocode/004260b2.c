/* Ghidra pseudocode, not original source. Address: 004260b2 */

void __thiscall FUN_004260b2(void *this,undefined4 param_1,int param_2,uint param_3)

{
  *(undefined4 *)((int)this + 4) = param_1;
  GetCursorPos((LPPOINT)((int)this + 0x10));
  *(uint *)((int)this + 0x18) = param_3 & 0xffff;
  *(uint *)((int)this + 0x1c) = param_3 >> 0x10;
  if (param_2 == 0x201) {
    *(undefined4 *)((int)this + 0x2c) = *(undefined4 *)((int)this + 0x28);
    *(undefined4 *)((int)this + 0x28) = 1;
  }
  else if (param_2 == 0x204) {
    *(undefined4 *)((int)this + 0x34) = *(undefined4 *)((int)this + 0x34);
    *(undefined4 *)((int)this + 0x30) = 2;
  }
  else if (param_2 == 0x203) {
    *(undefined4 *)((int)this + 0x2c) = *(undefined4 *)((int)this + 0x28);
    *(undefined4 *)((int)this + 0x28) = 5;
  }
  else if (param_2 == 0x206) {
    *(undefined4 *)((int)this + 0x34) = *(undefined4 *)((int)this + 0x30);
    *(undefined4 *)((int)this + 0x30) = 6;
  }
  else if (param_2 == 0x202) {
    *(undefined4 *)((int)this + 0x2c) = *(undefined4 *)((int)this + 0x28);
    *(undefined4 *)((int)this + 0x28) = 3;
  }
  else if (param_2 == 0x205) {
    *(undefined4 *)((int)this + 0x34) = *(undefined4 *)((int)this + 0x30);
    *(undefined4 *)((int)this + 0x30) = 4;
  }
  else {
    *(undefined4 *)((int)this + 0x34) = *(undefined4 *)((int)this + 0x30);
    *(undefined4 *)((int)this + 0x30) = 0;
  }
  return;
}

