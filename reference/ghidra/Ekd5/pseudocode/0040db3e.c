/* Ghidra pseudocode, not original source. Address: 0040db3e */

undefined1 __thiscall FUN_0040db3e(void *this,byte param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = FUN_0040d9c4(param_1);
  if (bVar1 == 0xff) {
    uVar2 = 0xff;
  }
  else {
    uVar2 = *(undefined1 *)((int)this + bVar1 + 0x26b);
  }
  return uVar2;
}

