/* Ghidra pseudocode, not original source. Address: 0047ef1f */

void __cdecl FUN_0047ef1f(int param_1)

{
  if (((HDC)(&DAT_004b9948)[param_1] != (HDC)0x0) &&
     (*(HGDIOBJ *)(&DAT_004b78f8 + param_1 * 4) != (HGDIOBJ)0x0)) {
    SelectObject((HDC)(&DAT_004b9948)[param_1],*(HGDIOBJ *)(&DAT_004b78f8 + param_1 * 4));
    DeleteObject((HGDIOBJ)(&DAT_004b7750)[param_1]);
    DeleteDC((HDC)(&DAT_004b9948)[param_1]);
  }
  return;
}

