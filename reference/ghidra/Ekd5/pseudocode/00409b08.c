/* Ghidra pseudocode, not original source. Address: 00409b08 */

int __thiscall FUN_00409b08(void *this,HDC param_1)

{
  HBITMAP pHVar1;
  int iVar2;
  
  if ((*(int *)this == 0) || (*(int *)((int)this + 4) == 0)) {
    iVar2 = 0;
  }
  else {
    if (*(int *)((int)this + 0x10) != 0) {
      DeleteObject(*(HGDIOBJ *)((int)this + 0x10));
    }
    pHVar1 = CreateDIBitmap(param_1,*(BITMAPINFOHEADER **)this,4,*(void **)((int)this + 4),
                            *(BITMAPINFO **)this,0);
    *(HBITMAP *)((int)this + 0x10) = pHVar1;
    iVar2 = *(int *)((int)this + 0x10);
  }
  return iVar2;
}

