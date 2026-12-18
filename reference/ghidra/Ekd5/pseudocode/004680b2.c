/* Ghidra pseudocode, not original source. Address: 004680b2 */

void __thiscall FUN_004680b2(void *this,HINSTANCE param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 0x54) = param_2;
  DialogBoxParamA(param_1,(LPCSTR)0x145,*(HWND *)((int)this + 0x54),FUN_0046d00b,(LPARAM)this);
  return;
}

