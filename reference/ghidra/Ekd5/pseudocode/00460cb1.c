/* Ghidra pseudocode, not original source. Address: 00460cb1 */

void __thiscall FUN_00460cb1(void *this,HWND param_1,uint param_2)

{
  FUN_00460d59(this);
  *(uint *)((int)this + 0x10) = param_2 & 0xffff;
  *(uint *)((int)this + 0x14) = param_2 >> 0x10;
  if ((((*(int *)((int)this + 0x10) < *(int *)((int)this + 0x28)) ||
       (*(int *)((int)this + 0x30) < *(int *)((int)this + 0x10))) ||
      (*(int *)((int)this + 0x14) < *(int *)((int)this + 0x2c))) ||
     (*(int *)((int)this + 0x34) < *(int *)((int)this + 0x14))) {
    FUN_00460d59(this);
  }
  else {
    SetCapture(param_1);
    *(undefined4 *)((int)this + 8) = *(undefined4 *)((int)this + 0x10);
    *(undefined4 *)((int)this + 0xc) = *(undefined4 *)((int)this + 0x14);
    *(undefined4 *)this = 1;
  }
  return;
}

