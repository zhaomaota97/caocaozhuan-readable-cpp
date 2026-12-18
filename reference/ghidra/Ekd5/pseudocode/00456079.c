/* Ghidra pseudocode, not original source. Address: 00456079 */

undefined * __cdecl FUN_00456079(int param_1)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  
  bVar1 = 0;
  while( true ) {
    if (0x72 < bVar1) {
      return (undefined *)0xffffffff;
    }
    iVar3 = FUN_0045f670((undefined4 *)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if ((iVar3 == param_1) &&
       (cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24)), cVar2 != '\0')) break;
    bVar1 = bVar1 + 1;
  }
  return &DAT_004b2c50 + (uint)bVar1 * 0x24;
}

