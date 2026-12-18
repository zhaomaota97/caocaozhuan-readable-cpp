/* Ghidra pseudocode, not original source. Address: 00406d87 */

uint __thiscall FUN_00406d87(void *this,undefined1 param_1)

{
  uint uVar1;
  
  switch(param_1) {
  case 0:
    uVar1 = (uint)*(byte *)((int)this + 0x15);
    break;
  case 1:
    uVar1 = (uint)*(byte *)((int)this + 0x16);
    break;
  case 2:
    uVar1 = (uint)*(byte *)((int)this + 0x17);
    break;
  case 3:
    uVar1 = (uint)*(byte *)((int)this + 0x18);
    break;
  case 4:
    uVar1 = (uint)*(byte *)((int)this + 0x19);
    break;
  case 5:
    uVar1 = *(uint *)((int)this + 0x1c);
    break;
  case 6:
    uVar1 = (uint)*(byte *)((int)this + 0x20);
    break;
  default:
    uVar1 = 0;
  }
  return uVar1;
}

