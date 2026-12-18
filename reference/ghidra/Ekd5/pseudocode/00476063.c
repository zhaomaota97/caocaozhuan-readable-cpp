/* Ghidra pseudocode, not original source. Address: 00476063 */

undefined4 __thiscall FUN_00476063(void *this,HWND param_1)

{
  BOOL BVar1;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 == 0) {
    FUN_0046359e(this,param_1,0x50000100,0x71,0xd,DAT_004b6a60,0x12e,(LPCTBBUTTON)&DAT_0048ea78,0xf,
                 0x18,0x18,0,0,0x14);
    if (*(int *)((int)this + 8) != 0) {
      FUN_0046367b(this,0x38);
      FUN_00462a32((void *)((int)this + 0x18),*(HWND *)((int)this + 8),DAT_004b5fdc,4,0x196,1,
                   DAT_00486828,DAT_0048682c,0);
      FUN_00462a32((void *)((int)this + 0x4c),*(HWND *)((int)this + 8),DAT_004b6014,0x12,
                   DAT_00486900,DAT_00486904,DAT_00486908,DAT_0048690c,0);
      FUN_00462a32((void *)((int)this + 0x80),*(HWND *)((int)this + 8),DAT_004b6018,0x13,
                   DAT_00486910,DAT_00486914,0x80,DAT_0048691c,0);
    }
  }
  return *(undefined4 *)((int)this + 8);
}

