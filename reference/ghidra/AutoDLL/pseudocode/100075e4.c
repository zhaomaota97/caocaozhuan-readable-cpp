/* Ghidra pseudocode, not original source. Address: 100075e4 */


undefined1 FUN_100075e4(int param_1,byte param_2)

{
  byte bVar1;
  
  if ((ushort)((short)param_1 - 0x20U) < 0x5b) {
    bVar1 = (&DAT_10017189)[(param_1 - 0x20U & 0x7f) * 2];
  }
  else {
    bVar1 = 0;
  }
  return (&DAT_10017188)[((uint)bVar1 * 9 + (uint)param_2 & 0x7f) * 2];
}

