/* Ghidra pseudocode, not original source. Address: 0047008d */

void __thiscall FUN_0047008d(void *this,HWND param_1,byte param_2)

{
  if (param_2 < 0x44) {
    *(byte *)((int)this + 0x2024) = param_2;
    FUN_0046d098(this,0x11d,param_1);
  }
  return;
}

