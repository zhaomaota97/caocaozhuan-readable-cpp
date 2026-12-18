/* Ghidra pseudocode, not original source. Address: 00406a75 */

char __cdecl FUN_00406a75(uint param_1)

{
  byte bVar1;
  char local_c;
  uint local_8;
  
  local_c = -1;
  if (param_1 < 0x200) {
    bVar1 = FUN_00406610((int)(&DAT_004a1b68 + param_1 * 0x48));
    local_8 = (uint)bVar1;
    switch(param_1) {
    case 0:
      local_c = (char)((ulonglong)local_8 % 3) + '(';
      break;
    case 1:
      local_c = (char)((ulonglong)local_8 % 3) + '+';
      break;
    case 2:
      local_c = (char)((ulonglong)local_8 % 3) + '.';
      break;
    case 3:
      local_c = (-(local_8 % 3 != 0) & 0x14U) + 0x39;
      break;
    case 0xf:
      local_c = (char)((ulonglong)local_8 % 3) + 'I';
      break;
    case 0x10:
      local_c = (char)((ulonglong)local_8 % 3) + 'F';
      break;
    case 0x11:
      local_c = (char)((ulonglong)local_8 % 3) + '1';
      break;
    case 0x13:
      local_c = (char)((ulonglong)local_8 % 3) + '4';
      break;
    case 0x20:
      local_c = (-(local_8 % 3 != 0) & 0xebU) + 0x4c;
      break;
    case 0x21:
      local_c = (-(local_8 % 3 != 0) & 0x14U) + 0x3a;
      break;
    case 0x22:
      local_c = ';';
      break;
    case 0x23:
    case 0xaa:
    case 0xab:
    case 0xac:
    case 0xad:
      local_c = '8';
      break;
    case 0x48:
      local_c = 'O';
      break;
    case 0x4c:
      local_c = '<';
      break;
    case 0x4d:
      local_c = '?';
      break;
    case 0x51:
      local_c = 'A';
      break;
    case 99:
      local_c = '<';
      break;
    case 100:
      local_c = '<';
      break;
    case 0x65:
      local_c = 'C';
      break;
    case 0x77:
      local_c = 'B';
      break;
    case 0x95:
      local_c = 'D';
      break;
    case 0xa2:
    case 0xa9:
      local_c = 'R';
      break;
    case 0xa3:
      local_c = 'P';
      break;
    case 0xa4:
      local_c = 'Q';
      break;
    case 0xa5:
      local_c = '@';
      break;
    case 0xa6:
      local_c = '=';
      break;
    case 0xa7:
      local_c = '=';
      break;
    case 0xa8:
      local_c = '=';
    }
  }
  else {
    local_c = -1;
  }
  return local_c;
}

