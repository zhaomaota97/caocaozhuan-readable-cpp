/* Ghidra pseudocode, not original source. Address: 00451cea */

void __thiscall FUN_00451cea(void *this,char param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  
  *(char *)((int)this + 0x6d) = param_1;
  if (param_1 == '\0') {
    param_1 = '\x1f';
  }
  for (bVar2 = 0; bVar2 < 0x30; bVar2 = bVar2 + 1) {
    for (bVar3 = 0; bVar3 < 0x30; bVar3 = bVar3 + 1) {
      cVar1 = param_1;
      if ((bVar2 + bVar3 & 1) != 0) {
        cVar1 = '\0';
      }
      *(char *)((int)this + (uint)bVar2 * 0x30 + bVar3 + 0x96f) = cVar1;
    }
  }
  return;
}

