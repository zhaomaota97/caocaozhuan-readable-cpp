/* Ghidra pseudocode, not original source. Address: 0047d107 */

void FUN_0047d107(void)

{
  int iVar1;
  undefined4 *puVar2;
  
  if (DAT_004b9948 != 0) {
    iVar1 = 0;
    if (0 < DAT_004bc028) {
      puVar2 = &DAT_004b9948;
      do {
        FUN_0047ef1f(iVar1);
        *puVar2 = 0;
        iVar1 = iVar1 + 1;
        puVar2 = puVar2 + 1;
      } while (iVar1 < DAT_004bc028);
    }
    SetMapMode(DAT_004b78e0,DAT_004ba3bc);
    SelectObject(DAT_004b78e0,DAT_004ba218);
    SelectObject(DAT_004b78e0,DAT_004b7a88);
    DeleteObject(DAT_004b9e00);
    DeleteDC(DAT_004b78e0);
    DeleteObject(DAT_004b9e04);
  }
  if (DAT_004b8bdc != (HGDIOBJ)0x0) {
    DeleteObject(DAT_004b8bdc);
    DAT_004b8bdc = (HGDIOBJ)0x0;
  }
  return;
}

