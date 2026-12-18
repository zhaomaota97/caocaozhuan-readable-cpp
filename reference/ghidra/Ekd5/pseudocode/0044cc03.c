/* Ghidra pseudocode, not original source. Address: 0044cc03 */

void FUN_0044cc03(void)

{
  byte bVar1;
  char cVar2;
  int iVar3;
  
  for (bVar1 = 0; bVar1 < 0x73; bVar1 = bVar1 + 1) {
    cVar2 = FUN_00418c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
    if (cVar2 == '\x02') {
      iVar3 = FUN_00472c90((int)(&DAT_004b2c50 + (uint)bVar1 * 0x24));
      if (iVar3 == 0) {
        FUN_00441744(&DAT_004b2c50 + (uint)bVar1 * 0x24,0,0);
      }
    }
  }
  return;
}

