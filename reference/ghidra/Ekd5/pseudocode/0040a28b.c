/* Ghidra pseudocode, not original source. Address: 0040a28b */

undefined4 __thiscall
FUN_0040a28b(void *this,HDC param_1,int param_2,int param_3,COLORREF param_4,COLORREF param_5,
            UINT param_6,char param_7)

{
  int cy;
  int cx;
  HIMAGELIST himl;
  undefined4 uVar1;
  UINT flags;
  int cInitial;
  int cGrow;
  
  cGrow = 1;
  cInitial = 1;
  flags = 0xff;
  cy = FUN_00409c11(this);
  cx = FUN_00409bf2(this);
  himl = ImageList_Create(cx,cy,flags,cInitial,cGrow);
  if (himl == (HIMAGELIST)0x0) {
    FUN_00474bd7(&DAT_00486ef0);
    uVar1 = 0;
  }
  else {
    if (*(int *)((int)this + 0x10) == 0) {
      FUN_0040a51c(this);
    }
    if (*(int *)((int)this + 0x14) == 0) {
      FUN_0040a58a(this,param_7);
    }
    if ((*(int *)((int)this + 0x10) == 0) || (*(int *)((int)this + 0x14) == 0)) {
      uVar1 = 0;
    }
    else {
      ImageList_Add(himl,*(HBITMAP *)((int)this + 0x10),*(HBITMAP *)((int)this + 0x14));
      ImageList_DrawEx(himl,0,param_1,param_2,param_3,0,0,param_5,param_4,param_6);
      ImageList_Destroy(himl);
      uVar1 = 1;
    }
  }
  return uVar1;
}

