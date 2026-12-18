/* Ghidra pseudocode, not original source. Address: 0040709a */

char __thiscall FUN_0040709a(void *this,undefined1 param_1,int param_2)

{
  char cVar1;
  
  cVar1 = '\0';
  switch(param_1) {
  case 0:
    cVar1 = *(char *)((int)this + 0x21);
    break;
  case 1:
    cVar1 = *(char *)((int)this + 0x22);
    break;
  case 2:
    cVar1 = *(char *)((int)this + 0x23);
    break;
  case 3:
    cVar1 = *(char *)((int)this + 0x24);
    break;
  case 4:
    cVar1 = *(char *)((int)this + 0x25);
  }
  if (param_2 != 0) {
    cVar1 = cVar1 << 1;
  }
  return cVar1;
}

