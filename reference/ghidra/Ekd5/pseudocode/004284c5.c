/* Ghidra pseudocode, not original source. Address: 004284c5 */

uint FUN_004284c5(void)

{
  uint in_EAX;
  uint uVar1;
  uint local_c;
  uint local_8;
  
  local_c = 0;
  for (local_8 = 1; (local_c < 0x20 && ((DAT_00498070 & local_8) != 0)); local_8 = local_8 << 1) {
    in_EAX = local_c + 1;
    local_c = in_EAX;
  }
  if (local_c == 0x20) {
    uVar1 = CONCAT22((short)(in_EAX >> 0x10),0xffff);
  }
  else {
    uVar1 = 1 << ((byte)local_c & 0x1f);
    DAT_00498070 = DAT_00498070 | uVar1;
    uVar1 = CONCAT22((short)(uVar1 >> 0x10),(undefined2)local_c);
  }
  return uVar1;
}

