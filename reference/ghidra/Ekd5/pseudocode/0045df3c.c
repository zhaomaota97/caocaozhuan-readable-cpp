/* Ghidra pseudocode, not original source. Address: 0045df3c */

byte FUN_0045df3c(POINT *param_1)

{
  byte bVar1;
  BOOL BVar2;
  
  bVar1 = 0;
  while ((bVar1 < 2 &&
         (BVar2 = PtInRect((RECT *)(&DAT_00486798 + (uint)bVar1 * 0x10),*param_1), BVar2 == 0))) {
    bVar1 = bVar1 + 1;
  }
  if (1 < bVar1) {
    bVar1 = 0xff;
  }
  return bVar1;
}

