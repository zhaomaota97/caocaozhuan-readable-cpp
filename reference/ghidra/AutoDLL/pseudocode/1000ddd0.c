/* Ghidra pseudocode, not original source. Address: 1000ddd0 */


bool FUN_1000ddd0(void)

{
  byte bVar1;
  
  bVar1 = (byte)DAT_1001e040 & 0x1f;
  return (DAT_1001f870 ^ DAT_1001e040) >> bVar1 != 0 ||
         (DAT_1001f870 ^ DAT_1001e040) << 0x20 - bVar1 != 0;
}

