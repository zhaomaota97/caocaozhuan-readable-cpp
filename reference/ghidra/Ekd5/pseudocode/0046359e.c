/* Ghidra pseudocode, not original source. Address: 0046359e */

undefined4 __thiscall
FUN_0046359e(void *this,HWND param_1,DWORD param_2,UINT param_3,int param_4,HINSTANCE param_5,
            UINT_PTR param_6,LPCTBBUTTON param_7,int param_8,int param_9,int param_10,int param_11,
            int param_12,UINT param_13)

{
  BOOL BVar1;
  HWND pHVar2;
  
  BVar1 = IsWindow(*(HWND *)((int)this + 8));
  if (BVar1 == 0) {
    pHVar2 = CreateToolbarEx(param_1,param_2,param_3,param_4,param_5,param_6,param_7,param_8,param_9
                             ,param_10,param_11,param_12,param_13);
    *(HWND *)((int)this + 8) = pHVar2;
    if (*(int *)((int)this + 8) != 0) {
      FUN_0046280a(this,*(undefined4 *)((int)this + 8));
    }
    *(undefined4 *)((int)this + 0xc) = 0;
    *(LPCTBBUTTON *)((int)this + 0x10) = param_7;
    *(int *)((int)this + 0x14) = param_8;
  }
  return *(undefined4 *)((int)this + 8);
}

