/* Ghidra pseudocode, not original source. Address: 0047f24b */

void __cdecl FUN_0047f24b(ushort param_1)

{
  short sVar1;
  
  sVar1 = 0;
  if ((param_1 < 0x70) || (0x79 < param_1)) {
    switch(param_1) {
    case 0x21:
      sVar1 = 0x4900;
      break;
    case 0x22:
      sVar1 = 0x5100;
      break;
    case 0x23:
      sVar1 = 0x4f00;
      break;
    case 0x24:
      sVar1 = 0x4700;
      break;
    case 0x25:
      sVar1 = 0x4b00;
      break;
    case 0x26:
      sVar1 = 0x4800;
      break;
    case 0x27:
      sVar1 = 0x4d00;
      break;
    case 0x28:
      sVar1 = 0x5000;
      break;
    case 0x2d:
      sVar1 = 0x5200;
      break;
    case 0x2e:
      sVar1 = 0x5300;
    }
  }
  else {
    sVar1 = (param_1 & 0xf) + 0x3b00;
  }
  if (sVar1 != 0) {
    FUN_0047f220(sVar1);
  }
  return;
}

