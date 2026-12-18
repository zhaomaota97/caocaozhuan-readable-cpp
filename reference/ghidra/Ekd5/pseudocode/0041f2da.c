/* Ghidra pseudocode, not original source. Address: 0041f2da */

void __thiscall FUN_0041f2da(void *this,HWND param_1)

{
  tagRECT local_40;
  undefined1 local_30 [4];
  undefined4 local_2c;
  undefined4 local_28;
  int local_24;
  int local_20;
  undefined4 local_1c;
  undefined4 local_18;
  int local_14;
  int local_10;
  tagPOINT local_c;
  
  if (*(int *)((int)this + 0x10) != 0) {
    GetClientRect(param_1,&local_40);
    mciSendCommandA((uint)DAT_00497ae0,0x843,0x20000,(DWORD_PTR)local_30);
    local_1c = local_2c;
    local_18 = local_28;
    local_14 = local_24;
    local_10 = local_20;
    *(int *)this = local_40.right / 2 - local_24 / 2;
    *(int *)((int)this + 4) = local_40.bottom / 2 - local_20 / 2;
    *(int *)((int)this + 8) = *(int *)this + local_24;
    *(int *)((int)this + 0xc) = *(int *)((int)this + 4) + local_20;
    local_c.x = *(LONG *)this;
    local_c.y = *(LONG *)((int)this + 4);
    ClientToScreen(param_1,&local_c);
    *(LONG *)this = local_c.x;
    *(LONG *)((int)this + 4) = local_c.y;
    SetWindowPos(DAT_00497a9c,(HWND)0x0,*(int *)this,*(int *)((int)this + 4) + 0x10,local_14,
                 local_10,0);
  }
  return;
}

