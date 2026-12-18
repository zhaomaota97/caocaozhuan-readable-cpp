/* Ghidra pseudocode, not original source. Address: 004333d2 */

bool FUN_004333d2(void)

{
  uint uVar1;
  
  FUN_0045965d((ushort *)&DAT_0048c994,0x9d);
  uVar1 = FUN_0042de12((ushort *)&DAT_0048c9ac,0);
  return (bool)('\x01' - ((uVar1 & 0xff) != 0));
}

