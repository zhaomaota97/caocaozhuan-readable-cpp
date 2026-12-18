/* Ghidra pseudocode, not original source. Address: 00462a32 */

undefined4 __thiscall
FUN_00462a32(void *this,HWND param_1,HWND param_2,undefined4 param_3,int param_4,int param_5,
            int param_6,int param_7,int param_8)

{
  HWND pHVar1;
  BOOL BVar2;
  
  pHVar1 = CreateWindowExA(0,s_STATIC_0048e6b4,&DAT_004b6908,0x5000100e,param_4,param_5,param_6 + 2,
                           param_7 + 2,param_1,(HMENU)0x0,DAT_004b6a60,(LPVOID)0x0);
  *(HWND *)((int)this + 8) = pHVar1;
  *(undefined4 *)((int)this + 0x10) = param_3;
  if (*(int *)((int)this + 8) != 0) {
    FUN_0046280a(this,*(undefined4 *)((int)this + 8));
    BVar2 = IsWindow(param_2);
    if (BVar2 != 0) {
      *(HWND *)((int)this + 0xc) = param_2;
      SetParent(*(HWND *)((int)this + 0xc),*(HWND *)((int)this + 8));
      MoveWindow(*(HWND *)((int)this + 0xc),0,0,param_6,param_7,0);
      FUN_00462b2c(this,param_8);
    }
  }
  return *(undefined4 *)((int)this + 8);
}

