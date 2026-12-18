/* Ghidra pseudocode, not original source. Address: 0040d955 */

void __thiscall FUN_0040d955(void *this,byte param_1)

{
  byte bVar1;
  
  bVar1 = FUN_0040d9c4(param_1);
  if ((bVar1 != 0xff) && (*(char *)((int)this + bVar1 + 0x26b) != '\0')) {
    *(char *)((int)this + bVar1 + 0x26b) = *(char *)((int)this + bVar1 + 0x26b) + -1;
  }
  return;
}

