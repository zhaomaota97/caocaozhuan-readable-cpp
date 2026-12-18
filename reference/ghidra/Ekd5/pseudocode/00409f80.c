/* Ghidra pseudocode, not original source. Address: 00409f80 */

UINT __thiscall FUN_00409f80(void *this,HDC param_1)

{
  int iVar1;
  undefined4 local_8;
  
  local_8 = 0;
  iVar1 = FUN_004096a0(param_1);
  if (iVar1 < 9) {
    if (*(int *)((int)this + 0xc) == 0) {
      FUN_00409d6e(this,param_1);
    }
    if (*(int *)((int)this + 0xc) != 0) {
      SelectPalette(param_1,*(HPALETTE *)((int)this + 0xc),0);
      local_8 = RealizePalette(param_1);
    }
  }
  return local_8;
}

