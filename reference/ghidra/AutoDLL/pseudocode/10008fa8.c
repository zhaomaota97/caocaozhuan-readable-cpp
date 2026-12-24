/* Ghidra pseudocode, not original source. Address: 10008fa8 */


uint __cdecl FUN_10008fa8(uint param_1)

{
  byte bVar1;
  
  bVar1 = 0x20 - ((byte)DAT_1001e040 & 0x1f) & 0x1f;
  return (param_1 >> bVar1 | param_1 << 0x20 - bVar1) ^ DAT_1001e040;
}

