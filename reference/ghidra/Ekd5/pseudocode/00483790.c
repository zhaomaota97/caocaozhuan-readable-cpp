/* Ghidra pseudocode, not original source. Address: 00483790 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_00483790(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  puVar2 = &DAT_004bcde8;
  for (iVar1 = 0x40; iVar1 != 0; iVar1 = iVar1 + -1) {
    *puVar2 = 0;
    puVar2 = puVar2 + 1;
  }
  *(undefined1 *)puVar2 = 0;
  DAT_004bcff0 = 0;
  _DAT_004bd884 = 0;
  DAT_004bcff4 = 0;
  _DAT_004bcff8 = 0;
  _DAT_004bcffc = 0;
  _DAT_004bd000 = 0;
  return;
}

