/* Ghidra pseudocode, not original source. Address: 0046e1ac */

void __thiscall FUN_0046e1ac(void *this,uint param_1,int param_2)

{
  HWND pHVar1;
  BOOL BVar2;
  
  param_1 = param_1 % *(uint *)((int)this + 0x48);
  if ((param_2 == 0) || ((int)param_1 < 1)) {
    SetDlgItemTextA(*(HWND *)((int)this + 4),0x59d,&DAT_004b6928);
    *(undefined1 *)((int)this + 0x40) = 0;
    BVar2 = 0;
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),1);
    EnableWindow(pHVar1,BVar2);
    if (*(int *)((int)this + 0x3c) == 0) {
      FUN_0040c7a9(&DAT_004a1140 + *(int *)((int)this + 0x44) * 0x19,0);
      FUN_0045f710(&DAT_004a1140 + *(int *)((int)this + 0x44) * 0x19);
      FUN_0046dcbb(this,&DAT_00486dc0);
    }
    else {
      FUN_0040e070((int)(&DAT_004a1140 + *(int *)((int)this + 0x44) * 0x19));
      FUN_0045f710(&DAT_004a1140 + *(int *)((int)this + 0x44) * 0x19);
      FUN_0046dcbb(this,&DAT_00486da8);
    }
  }
  else {
    for (; (int)(uint)*(byte *)((int)this + 0x41) < (int)param_1;
        param_1 = param_1 - *(uint *)((int)this + 0x48) / 10) {
    }
    *(undefined1 *)((int)this + 0x40) = (undefined1)param_1;
    SetDlgItemInt(*(HWND *)((int)this + 4),0x59d,(uint)*(byte *)((int)this + 0x40),0);
    SendDlgItemMessageA(*(HWND *)((int)this + 4),0x59d,0xb1,(uint)*(byte *)((int)this + 0x4c),
                        (uint)*(byte *)((int)this + 0x4c));
    FUN_0046dde0((int)this);
    BVar2 = 1;
    pHVar1 = GetDlgItem(*(HWND *)((int)this + 4),1);
    EnableWindow(pHVar1,BVar2);
  }
  return;
}

