/* Ghidra pseudocode, not original source. Address: 00479f5f */

void __thiscall FUN_00479f5f(void *this,HINSTANCE param_1,HWND param_2)

{
  *(HWND *)((int)this + 0x50) = param_2;
  DialogBoxParamA(param_1,(LPCSTR)0xba,param_2,FUN_0047ae9c,(LPARAM)this);
  return;
}

