/* Ghidra pseudocode, not original source. Address: 004621bb */

/* WARNING: Removing unreachable block (ram,0x00462306) */

uint __cdecl FUN_004621bb(int param_1,char *param_2)

{
  byte bVar1;
  int iVar2;
  uint uVar3;
  uint local_8;
  
  iVar2 = FUN_0040c76e((uint)(&DAT_004a1140 + param_1 * 0x19));
  if (iVar2 == 0) {
    bVar1 = FUN_0041dd70((int)(&DAT_004a1140 + param_1 * 0x19));
  }
  else {
    bVar1 = FUN_0041ddb0((int)(&DAT_004a1140 + param_1 * 0x19));
  }
  local_8 = (uint)bVar1;
  uVar3 = FUN_0040c812((uint)(&DAT_004a1140 + param_1 * 0x19));
  switch(uVar3 & 0xff) {
  case 0:
  case 1:
  case 2:
  case 3:
  case 4:
  case 5:
  case 0xd:
  case 0xf:
  case 0x10:
  case 0x11:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x16:
  case 0x17:
  case 0x18:
  case 0x19:
  case 0x1a:
  case 0x1b:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x20:
  case 0x21:
  case 0x26:
  case 0x27:
  case 0x28:
  case 0x2a:
  case 0x2c:
  case 0x2f:
  case 0x30:
  case 0x31:
  case 0x32:
  case 0x33:
  case 0x39:
  case 0x3a:
    local_8 = 0;
    if (param_2 != (char *)0x0) {
      FUN_0047fc7d(param_2,&DAT_0048e690);
    }
    break;
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xe:
  case 0x2d:
  case 0x2e:
  case 0x34:
  case 0x35:
  case 0x36:
  case 0x37:
  case 0x38:
    if (param_2 != (char *)0x0) {
      if (local_8 == 0xff) {
        FUN_0047fc7d(param_2,&DAT_0048e6a4);
      }
      else if (local_8 == 0) {
        FUN_0047fc7d(param_2,&DAT_0048e6ac);
      }
      else {
        wsprintfA(param_2,&DAT_0048e6a8,local_8);
      }
    }
    break;
  case 0x15:
  case 0x22:
  case 0x23:
  case 0x24:
  case 0x25:
    if (param_2 != (char *)0x0) {
      wsprintfA(param_2,s___d___0048e694,local_8);
    }
    break;
  case 0x29:
  case 0x2b:
    if (param_2 != (char *)0x0) {
      wsprintfA(param_2,s___d___0048e69c,local_8);
    }
  }
  return local_8;
}

