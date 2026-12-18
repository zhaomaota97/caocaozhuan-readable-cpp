/* Ghidra pseudocode, not original source. Address: 00483c00 */

void FUN_00483c00(void)

{
  if ((DAT_004bcca0 == 1) || ((DAT_004bcca0 == 0 && (DAT_0048f324 == 1)))) {
    FUN_00483c40((undefined *)0xfc);
    if (DAT_004bd008 != (code *)0x0) {
      (*DAT_004bd008)();
    }
    FUN_00483c40((undefined *)0xff);
  }
  return;
}

