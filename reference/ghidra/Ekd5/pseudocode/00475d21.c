/* Ghidra pseudocode, not original source. Address: 00475d21 */

undefined4 __thiscall FUN_00475d21(void *this,HWND param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 == 0) {
    FUN_0046359e(this,param_1,0x50000100,0x71,0xd,DAT_004b6a60,0x6a,(LPCTBBUTTON)&DAT_0048e9b0,10,
                 0x18,0x1c,0,0,0x14);
    if (*(int *)((int)this + 8) != 0) {
      FUN_00462a32((void *)((int)this + 0x18),*(HWND *)((int)this + 8),DAT_004b6014,0x12,0x10e,2,
                   DAT_00486908,DAT_0048690c,0);
      FUN_00462a32((void *)((int)this + 0x4c),*(HWND *)((int)this + 8),DAT_004b6018,0x13,0x1bf,2,
                   DAT_00486918,DAT_0048691c,0);
      FUN_00462a32((void *)((int)this + 0x80),*(HWND *)((int)this + 8),DAT_004b5fdc,4,0x156,0x19,200
                   ,8,0);
      FUN_00462f79((void *)((int)this + 0xb4),*(HWND *)((int)this + 8),0x15e,0x142,0x16,0);
      FUN_00462f79((void *)((int)this + 0xe0),*(HWND *)((int)this + 8),0x15f,0x222,0x16,0);
    }
    *(undefined4 *)((int)this + 0x10c) = 0;
  }
  return *(undefined4 *)((int)this + 8);
}

