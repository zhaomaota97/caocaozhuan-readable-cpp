/* Ghidra pseudocode, not original source. Address: 0046305a */

void __thiscall FUN_0046305a(void *this,int param_1)

{
  if (param_1 == 0) {
    ShowWindow(*(HWND *)((int)this + 8),0);
  }
  else {
    ShowWindow(*(HWND *)((int)this + 8),5);
  }
  return;
}

