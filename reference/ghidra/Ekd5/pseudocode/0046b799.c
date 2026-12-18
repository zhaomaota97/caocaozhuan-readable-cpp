/* Ghidra pseudocode, not original source. Address: 0046b799 */

void __thiscall FUN_0046b799(void *this,HINSTANCE param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 4) = param_2;
  DialogBoxParamA(param_1,(LPCSTR)0x149,*(HWND *)((int)this + 4),FUN_0046cea9,(LPARAM)this);
  return;
}

