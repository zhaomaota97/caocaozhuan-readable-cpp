/* Ghidra pseudocode, not original source. Address: 00409fe8 */

undefined4 __thiscall
FUN_00409fe8(void *this,HDC param_1,int param_2,int param_3,int param_4,int param_5)

{
  int SrcHeight;
  int SrcWidth;
  undefined4 uVar1;
  void *lpBits;
  BITMAPINFO *lpbmi;
  UINT iUsage;
  DWORD rop;
  
  if ((*(int *)this == 0) || (*(int *)((int)this + 4) == 0)) {
    uVar1 = 0;
  }
  else {
    if (param_4 < 0) {
      param_4 = FUN_00409bf2(this);
    }
    if (param_5 < 0) {
      param_5 = FUN_00409c11(this);
    }
    FUN_00409f80(this,param_1);
    SetStretchBltMode(param_1,3);
    rop = 0xcc0020;
    iUsage = 0;
    lpbmi = *(BITMAPINFO **)this;
    lpBits = *(void **)((int)this + 4);
    SrcHeight = FUN_00409c11(this);
    SrcWidth = FUN_00409bf2(this);
    StretchDIBits(param_1,param_2,param_3,param_4,param_5,0,0,SrcWidth,SrcHeight,lpBits,lpbmi,iUsage
                  ,rop);
    uVar1 = 1;
  }
  return uVar1;
}

