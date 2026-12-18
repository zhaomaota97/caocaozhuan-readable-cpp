/* Ghidra pseudocode, not original source. Address: 00462f79 */

undefined4 __thiscall
FUN_00462f79(void *this,HWND param_1,uint param_2,int param_3,int param_4,int param_5)

{
  int nHeight;
  int nWidth;
  HWND pHVar1;
  HDC hDC;
  HMENU hMenu;
  HMODULE hInstance;
  LPVOID lpParam;
  
  FUN_0040971d((void *)((int)this + 0x10),DAT_004b6a60,param_2);
  lpParam = (LPVOID)0x0;
  hMenu = (HMENU)0x0;
  hInstance = DAT_004b6a60;
  nHeight = FUN_00409c11((int *)((int)this + 0x10));
  nWidth = FUN_00409bf2((int *)((int)this + 0x10));
  pHVar1 = CreateWindowExA(0,s_STATIC_0048e6bc,&DAT_004b690c,0x4000000e,param_3,param_4,nWidth,
                           nHeight,param_1,hMenu,hInstance,lpParam);
  *(HWND *)((int)this + 8) = pHVar1;
  if (*(int *)((int)this + 8) != 0) {
    FUN_0046280a(this,*(undefined4 *)((int)this + 8));
    if (*(int *)((int)this + 0xc) == 0) {
      FUN_0040a51c((int *)((int)this + 0x10));
    }
    else {
      hDC = GetDC(*(HWND *)((int)this + 8));
      FUN_00409b08((void *)((int)this + 0x10),hDC);
      ReleaseDC(*(HWND *)((int)this + 8),hDC);
    }
    FUN_0046305a(this,param_5);
  }
  return *(undefined4 *)((int)this + 8);
}

