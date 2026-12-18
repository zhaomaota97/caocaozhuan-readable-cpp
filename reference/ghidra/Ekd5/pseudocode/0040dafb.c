/* Ghidra pseudocode, not original source. Address: 0040dafb */

void __thiscall FUN_0040dafb(void *this,byte param_1,undefined1 param_2)

{
  byte bVar1;
  
  bVar1 = FUN_0040d9c4(param_1);
  if (bVar1 != 0xff) {
    *(undefined1 *)((int)this + bVar1 + 0x26b) = param_2;
  }
  return;
}

