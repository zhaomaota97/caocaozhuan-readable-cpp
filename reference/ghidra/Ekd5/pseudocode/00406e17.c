/* Ghidra pseudocode, not original source. Address: 00406e17 */

void __thiscall FUN_00406e17(void *this,undefined1 param_1,int param_2)

{
  int iVar1;
  
  switch(param_1) {
  case 0:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x15),param_2,0xff);
    *(char *)((int)this + 0x15) = (char)iVar1;
    break;
  case 1:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x16),param_2,0xff);
    *(char *)((int)this + 0x16) = (char)iVar1;
    break;
  case 2:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x17),param_2,0xff);
    *(char *)((int)this + 0x17) = (char)iVar1;
    break;
  case 3:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x18),param_2,0xff);
    *(char *)((int)this + 0x18) = (char)iVar1;
    break;
  case 4:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x19),param_2,0xff);
    *(char *)((int)this + 0x19) = (char)iVar1;
    break;
  case 5:
    iVar1 = FUN_0047fa89(*(int *)((int)this + 0x1c),param_2,500);
    *(int *)((int)this + 0x1c) = iVar1;
    break;
  case 6:
    iVar1 = FUN_0047fa89((uint)*(byte *)((int)this + 0x20),param_2,0xfa);
    *(char *)((int)this + 0x20) = (char)iVar1;
  }
  return;
}

