/* Ghidra pseudocode, not original source. Address: 0040b540 */

void __thiscall FUN_0040b540(void *this,HDC param_1,BOOL param_2)

{
  if (*(int *)this == 0) {
    FUN_0040b3ac(this);
  }
  if (*(int *)this != 0) {
    SelectPalette(param_1,*(HPALETTE *)this,param_2);
    RealizePalette(param_1);
  }
  return;
}

