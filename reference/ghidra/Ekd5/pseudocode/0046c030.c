/* Ghidra pseudocode, not original source. Address: 0046c030 */

void __thiscall FUN_0046c030(void *this,HINSTANCE param_1,undefined4 param_2)

{
  *(undefined4 *)((int)this + 4) = param_2;
  DialogBoxParamA(param_1,(LPCSTR)0x148,*(HWND *)((int)this + 4),FUN_0046cf36,(LPARAM)this);
  return;
}

