/* Ghidra pseudocode, not original source. Address: 004629df */

void __thiscall FUN_004629df(void *this,UINT param_1,WPARAM param_2,LPARAM param_3)

{
  CallWindowProcA(*(WNDPROC *)((int)this + 4),*(HWND *)((int)this + 8),param_1,param_2,param_3);
  return;
}

