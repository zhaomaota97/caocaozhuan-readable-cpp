/* Ghidra pseudocode, not original source. Address: 0046a9cd */

void __thiscall FUN_0046a9cd(void *this,HINSTANCE param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 4) = param_2;
  DialogBoxParamA(param_1,(LPCSTR)0x147,*(HWND *)((int)this + 4),FUN_0046ce1c,(LPARAM)this);
  return;
}

