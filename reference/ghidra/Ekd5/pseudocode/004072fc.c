/* Ghidra pseudocode, not original source. Address: 004072fc */

uint __thiscall FUN_004072fc(void *this,uint param_1)

{
  byte bVar1;
  uint in_EAX;
  uint uVar2;
  
  if (param_1 < 5) {
    switch(param_1) {
    case 0:
      bVar1 = *(byte *)((int)this + 0x21);
      break;
    case 1:
      bVar1 = *(byte *)((int)this + 0x22);
      break;
    case 2:
      bVar1 = *(byte *)((int)this + 0x23);
      break;
    case 3:
      bVar1 = *(byte *)((int)this + 0x24);
      break;
    case 4:
      bVar1 = *(byte *)((int)this + 0x25);
      break;
    default:
      return param_1 & 0xffffff00;
    }
    if (bVar1 < 0x2d) {
      if (bVar1 < 0x23) {
        if (bVar1 < 0x19) {
          uVar2 = 1;
        }
        else {
          uVar2 = 2;
        }
      }
      else {
        uVar2 = 3;
      }
    }
    else {
      uVar2 = 4;
    }
  }
  else {
    uVar2 = in_EAX & 0xffffff00;
  }
  return uVar2;
}

