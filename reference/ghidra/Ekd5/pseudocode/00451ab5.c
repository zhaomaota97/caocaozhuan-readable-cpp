/* Ghidra pseudocode, not original source. Address: 00451ab5 */

void __thiscall
FUN_00451ab5(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3,undefined4 param_4)

{
  undefined4 local_10;
  undefined4 local_c;
  
  *(undefined4 *)((int)this + 0x3c) = param_1;
  *(undefined4 *)((int)this + 0x40) = param_2;
  *(undefined4 *)((int)this + 0x14) = param_3;
  *(undefined4 *)((int)this + 0x18) = param_4;
  *(undefined4 *)((int)this + 4) = 0;
  *(undefined4 *)((int)this + 8) = 0;
  *(undefined4 *)((int)this + 0x48) = 0;
  *(undefined4 *)((int)this + 0x4c) = 0;
  *(undefined4 *)((int)this + 0x50) = 0;
  *(undefined1 *)((int)this + 0x54) = 0xff;
  *(undefined1 *)((int)this + 0x55) = 0xff;
  *(undefined4 *)((int)this + 0x58) = 0xffff;
  *(undefined4 *)((int)this + 0x5c) = 0xffff;
  *(undefined1 *)((int)this + 0x60) = 0;
  *(undefined1 *)((int)this + 0x61) = 0;
  *(undefined4 *)this = 1;
  *(undefined4 *)((int)this + 100) = 0;
  *(undefined4 *)((int)this + 0x68) = 0;
  *(undefined1 *)((int)this + 0x6c) = 0xff;
  *(undefined1 *)((int)this + 0x6d) = 0xff;
  *(undefined1 *)((int)this + 0x6e) = 0xff;
  *(uint *)((int)this + 0x34) = (uint)DAT_004b422c * 0x30;
  *(uint *)((int)this + 0x38) = (uint)DAT_004b422d * 0x30;
  if (*(int *)((int)this + 0x2c) < *(int *)((int)this + 0x34)) {
    local_c = *(undefined4 *)((int)this + 0x2c);
  }
  else {
    local_c = *(undefined4 *)((int)this + 0x34);
  }
  *(undefined4 *)((int)this + 0x24) = local_c;
  if (*(int *)((int)this + 0x30) < *(int *)((int)this + 0x38) + 0x38) {
    local_10 = *(int *)((int)this + 0x30);
  }
  else {
    local_10 = *(int *)((int)this + 0x38) + 0x38;
  }
  *(int *)((int)this + 0x28) = local_10;
  *(undefined1 *)((int)this + 0x1b85) = 0xff;
  return;
}

