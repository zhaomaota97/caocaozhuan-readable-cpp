/* Ghidra pseudocode, not original source. Address: 0043f38b */

void __cdecl FUN_0043f38b(char param_1,uint param_2,undefined1 param_3)

{
  undefined1 uVar1;
  int local_c;
  
  if (param_1 != '\x14') {
    if (((param_2 & 0xff) == 0xff) && ((param_2 >> 8 & 0xff) == 0xff)) {
      uVar1 = 0x1e;
    }
    else {
      uVar1 = FUN_00435991((byte *)&param_2);
    }
    switch(uVar1) {
    case 2:
      local_c = 0x1b;
      break;
    default:
      switch(param_1) {
      case '\0':
      case '\x03':
      case '\x04':
      case '\v':
      case '\r':
        local_c = 0x18;
        break;
      default:
        local_c = 0x17;
        break;
      case '\x05':
      case '\x15':
      case '\x16':
        local_c = 0x19;
      }
      break;
    case 7:
      local_c = 0x1a;
      break;
    case 9:
    case 0xd:
      local_c = 0x1d;
      break;
    case 10:
      local_c = 0x1c;
    }
    FUN_0047467a(&DAT_004b69b0,local_c,0);
  }
  return;
}

