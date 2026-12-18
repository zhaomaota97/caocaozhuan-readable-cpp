/* Ghidra pseudocode, not original source. Address: 0045c614 */

undefined1 __thiscall FUN_0045c614(void *this,uint param_1,uint param_2)

{
  uint uVar1;
  undefined1 uVar2;
  
  if ((param_1 / 0x32 < 8) && (param_2 >> 6 < 2)) {
    uVar1 = param_1 / 0x32 + (param_2 >> 6) * 8;
    if (uVar1 < *(uint *)((int)this + 0x108)) {
      uVar2 = *(undefined1 *)((int)this + uVar1 + 0x28);
    }
    else {
      uVar2 = 0xff;
    }
  }
  else {
    uVar2 = 0xff;
  }
  return uVar2;
}

