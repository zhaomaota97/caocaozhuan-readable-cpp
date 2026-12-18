/* Ghidra pseudocode, not original source. Address: 0046f034 */

void __thiscall FUN_0046f034(void *this,int param_1,undefined1 param_2,undefined1 param_3)

{
  uint uVar1;
  
  *(undefined1 *)((int)this + 0xc) = (undefined1)param_1;
  uVar1 = FUN_0040c6ea((uint)(&DAT_004a1140 + param_1 * 0x19));
  if ((uVar1 & 0xff) < 2) {
    *(undefined1 *)((int)this + 0xe) = param_2;
    *(undefined1 *)((int)this + 0xf) = param_3;
  }
  else {
    *(undefined1 *)((int)this + 0xe) = 0xff;
    *(undefined1 *)((int)this + 0xf) = 0xff;
  }
  *(undefined1 *)((int)this + 0xd) = 200;
  *(undefined4 *)((int)this + 0x10) = 1;
  FUN_0046d098(this,0x149,DAT_004b6a68);
  return;
}

