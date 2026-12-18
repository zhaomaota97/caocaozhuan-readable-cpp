/* Ghidra pseudocode, not original source. Address: 00453978 */

void FUN_00453978(void)

{
  byte bVar1;
  byte bVar2;
  
  for (bVar1 = 0; bVar1 < DAT_004b422d; bVar1 = bVar1 + 1) {
    for (bVar2 = 0; bVar2 < DAT_004b422c; bVar2 = bVar2 + 1) {
      FUN_00453840(bVar2,bVar1);
    }
  }
  return;
}

