/* Ghidra pseudocode, not original source. Address: 00425627 */

undefined4 __thiscall FUN_00425627(void *this,byte param_1,byte param_2)

{
  char cVar1;
  int iVar2;
  undefined4 uVar3;
  
  FUN_004251e1(this,param_1,param_2);
  cVar1 = FUN_00425ad0(*(int *)((int)this + 8));
  iVar2 = FUN_0041fec9(*(byte *)this,(uint)*(byte *)((int)this + 1),(uint)(cVar1 == '\a'));
  if (iVar2 == 0) {
    uVar3 = *(undefined4 *)((int)this + 0x4ac);
  }
  else {
    if (((byte)(&DAT_004866c0)[*(byte *)this] < 100) || ((&DAT_004866c0)[*(byte *)this] == -1)) {
      *(undefined4 *)((int)this + 0x4b0) = 0;
    }
    else {
      uVar3 = FUN_004217ff(this,(uint)(byte)(&DAT_004866c0)[*(byte *)this]);
      *(undefined4 *)((int)this + 0x4b0) = uVar3;
    }
    switch(*(undefined1 *)this) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 0xb:
    case 0xc:
    case 0xd:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x41:
      *(undefined1 *)((int)this + 0x254) = 0x40;
      FUN_0042313e(this);
      break;
    case 0xe:
      *(undefined1 *)((int)this + 0x254) = 0x40;
      FUN_0042423a(this);
      break;
    case 0x16:
      *(undefined1 *)((int)this + 0x254) = 0x50;
      FUN_0042313e(this);
      break;
    case 0x17:
    case 0x18:
      *(undefined1 *)((int)this + 0x254) = 0x62;
      FUN_0042335b(this,0);
      break;
    case 0x19:
    case 0x1a:
      *(undefined1 *)((int)this + 0x254) = 100;
      FUN_0042335b(this,0);
      break;
    case 0x1b:
    case 0x1c:
      *(undefined1 *)((int)this + 0x254) = 0x60;
      FUN_0042335b(this,0);
      break;
    case 0x1d:
    case 0x1e:
      *(undefined1 *)((int)this + 0x254) = 0x61;
      FUN_0042335b(this,0);
      break;
    case 0x1f:
    case 0x20:
      *(undefined1 *)((int)this + 0x254) = 0x71;
      FUN_00423549(this,0);
      break;
    case 0x21:
    case 0x22:
      *(undefined1 *)((int)this + 0x254) = 0x70;
      FUN_00423549(this,0);
      break;
    case 0x23:
    case 0x24:
      *(undefined1 *)((int)this + 0x254) = 0x72;
      FUN_00423549(this,0);
      break;
    case 0x25:
      *(undefined1 *)((int)this + 0x254) = 0x74;
      FUN_00423549(this,0);
      break;
    case 0x26:
      *(undefined1 *)((int)this + 0x254) = 0xff;
      FUN_00423edc(this);
      break;
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2a:
    case 0x2b:
      *(undefined1 *)((int)this + 0x254) = 0x80;
      FUN_0042378d(this);
      break;
    case 0x2c:
    case 0x2d:
      *(undefined1 *)((int)this + 0x254) = 0x90;
      FUN_0042378d(this);
      break;
    case 0x2e:
    case 0x2f:
      *(undefined1 *)((int)this + 0x254) = 0xbf;
      FUN_00423549(this,1);
      break;
    case 0x30:
      *(undefined1 *)((int)this + 0x254) = 0xa8;
      FUN_0042335b(this,1);
      break;
    case 0x31:
    case 0x32:
      *(undefined1 *)((int)this + 0x254) = 0xa2;
      FUN_0042335b(this,1);
      break;
    case 0x33:
    case 0x34:
      *(undefined1 *)((int)this + 0x254) = 0xa4;
      FUN_0042335b(this,1);
      break;
    case 0x35:
    case 0x36:
      *(undefined1 *)((int)this + 0x254) = 0xa0;
      FUN_0042335b(this,1);
      break;
    case 0x37:
    case 0x38:
      *(undefined1 *)((int)this + 0x254) = 0xa1;
      FUN_0042335b(this,1);
      break;
    case 0x39:
      *(undefined1 *)((int)this + 0x254) = 0xb8;
      FUN_00423960(this);
      break;
    case 0x3a:
    case 0x3b:
    case 0x3c:
      *(undefined1 *)((int)this + 0x254) = 0xc0;
      FUN_00423b2f(this);
      break;
    case 0x3d:
      *(undefined1 *)((int)this + 0x254) = 0xa0;
      FUN_00423cc0(this);
      break;
    case 0x3e:
      *(undefined1 *)((int)this + 0x254) = 0x90;
      FUN_00423d6c(this);
      break;
    case 0x3f:
      *(undefined1 *)((int)this + 0x254) = 0xaf;
      FUN_00423cc0(this);
      break;
    case 0x40:
      *(undefined1 *)((int)this + 0x254) = 0x40;
      FUN_00424e9e(this);
      break;
    case 0x42:
      *(undefined1 *)((int)this + 0x254) = 0xff;
      FUN_00424810(this);
      break;
    case 0x43:
      *(undefined1 *)((int)this + 0x254) = 0xbf;
      FUN_00424513(this);
      break;
    default:
      *(undefined1 *)((int)this + 0x254) = 0;
    }
    if (*(int *)((int)this + 0x4b0) != 0) {
      FUN_0040269b(&DAT_00492788);
    }
    FUN_00422f0d(this);
    uVar3 = *(undefined4 *)((int)this + 0x4ac);
  }
  return uVar3;
}

