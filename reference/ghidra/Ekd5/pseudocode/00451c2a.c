/* Ghidra pseudocode, not original source. Address: 00451c2a */

void __thiscall FUN_00451c2a(void *this,undefined1 param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  
  *(undefined1 *)((int)this + 0x6c) = param_1;
  for (bVar3 = 0; bVar3 < 0x30; bVar3 = bVar3 + 1) {
    for (bVar2 = 0; bVar2 < 0x30; bVar2 = bVar2 + 1) {
      if ((bVar3 + bVar2 & 1) == 0) {
        uVar1 = *(undefined1 *)((int)this + 0x6c);
      }
      else {
        uVar1 = 0;
      }
      *(undefined1 *)((int)this + (uint)bVar3 * 0x30 + bVar2 + 0x6f) = uVar1;
    }
  }
  return;
}

