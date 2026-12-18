/* Ghidra pseudocode, not original source. Address: 0040a095 */

undefined4 __thiscall
FUN_0040a095(void *this,HDC param_1,int param_2,int param_3,int param_4,int param_5)

{
  int iVar1;
  HDC hdc;
  int wSrc;
  DWORD rop;
  
  if ((*(int *)((int)this + 0x10) == 0) && (iVar1 = FUN_00409b6d(this), iVar1 == 0)) {
    return 0;
  }
  if (param_4 < 0) {
    param_4 = FUN_00409bf2(this);
  }
  if (param_5 < 0) {
    param_5 = FUN_00409c11(this);
  }
  hdc = CreateCompatibleDC(param_1);
  SelectObject(hdc,*(HGDIOBJ *)((int)this + 0x10));
  SetStretchBltMode(param_1,3);
  rop = 0xcc0020;
  iVar1 = FUN_00409c11(this);
  wSrc = FUN_00409bf2(this);
  StretchBlt(param_1,param_2,param_3,param_4,param_5,hdc,0,0,wSrc,iVar1,rop);
  DeleteDC(hdc);
  return 1;
}

