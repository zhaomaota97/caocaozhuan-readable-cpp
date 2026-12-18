/* Ghidra pseudocode, not original source. Address: 0041f13b */

bool __thiscall FUN_0041f13b(void *this,HWND param_1,undefined4 param_2)

{
  MCIERROR MVar1;
  DWORD dwThreadId;
  bool bVar2;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  undefined4 local_40;
  undefined4 local_3c;
  HWND local_38;
  int local_34;
  undefined1 local_30 [4];
  HWND local_2c;
  undefined4 local_28;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  int local_8;
  
  local_8 = 0;
  if (*(int *)((int)this + 0x10) != 0) {
    FUN_0041f0cb(this,param_1);
  }
  local_50 = 0;
  local_4c = 0;
  local_48 = 0;
  local_44 = param_2;
  local_40 = 0;
  local_3c = 0x80000000;
  local_38 = param_1;
  local_34 = 0;
  do {
    if (4 < local_34) {
LAB_0041f1cc:
      bVar2 = local_8 == 0;
      if (bVar2) {
        MessageBoxA(param_1,&DAT_0048b734,&DAT_0048b720,0x30);
        *(undefined4 *)((int)this + 0x10) = 0;
      }
      else {
        DAT_00497ae0 = (ushort)local_4c;
        *(undefined4 *)((int)this + 0x10) = 1;
        local_18 = 0;
        local_14 = 0;
        local_10 = 5;
        local_c = 0;
        mciSendCommandA((uint)DAT_00497ae0,0x841,0x40000,(DWORD_PTR)&local_18);
        local_28 = 0x4001;
        mciSendCommandA((uint)DAT_00497ae0,0x814,0x100,(DWORD_PTR)local_30);
        DAT_00497a9c = local_2c;
        FUN_0041f2da(this,param_1);
        InvalidateRect(param_1,(RECT *)0x0,0);
        UpdateWindow(param_1);
        SetActiveWindow(DAT_004b6a68);
        dwThreadId = GetWindowThreadProcessId(DAT_00497a9c,(LPDWORD)0x0);
        DAT_00497a98 = SetWindowsHookExA(3,FUN_0041efbe,DAT_004b6a60,dwThreadId);
      }
      return !bVar2;
    }
    MVar1 = mciSendCommandA(0,0x803,0x30200,(DWORD_PTR)&local_50);
    if (MVar1 == 0) {
      local_8 = 1;
      goto LAB_0041f1cc;
    }
    local_34 = local_34 + 1;
  } while( true );
}

