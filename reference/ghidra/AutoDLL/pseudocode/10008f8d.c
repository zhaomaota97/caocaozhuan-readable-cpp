/* Ghidra pseudocode, not original source. Address: 10008f8d */


uint __cdecl FUN_10008f8d(uint param_1)

{
  byte bVar1;
  
  bVar1 = (byte)DAT_1001e040 & 0x1f;
  return (param_1 ^ DAT_1001e040) >> bVar1 | (param_1 ^ DAT_1001e040) << 0x20 - bVar1;
}

