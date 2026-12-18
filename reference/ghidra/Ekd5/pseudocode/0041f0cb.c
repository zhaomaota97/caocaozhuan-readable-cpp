/* Ghidra pseudocode, not original source. Address: 0041f0cb */

undefined4 __thiscall FUN_0041f0cb(void *this,HWND param_1)

{
  undefined1 local_8 [4];
  
  if (*(int *)((int)this + 0x10) != 0) {
    UnhookWindowsHookEx(DAT_00497a98);
    mciSendCommandA((uint)DAT_00497ae0,0x804,0,(DWORD_PTR)local_8);
    *(undefined4 *)((int)this + 0x14) = 0;
    *(undefined4 *)((int)this + 0x10) = 0;
    InvalidateRect(param_1,(RECT *)0x0,1);
    UpdateWindow(param_1);
  }
  return 1;
}

