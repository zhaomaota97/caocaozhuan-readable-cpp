/* Ghidra pseudocode, not original source. Address: 0047026d */

void __thiscall FUN_0047026d(void *this,undefined4 param_1,undefined4 param_2,uint param_3)

{
  POINT pt;
  BOOL BVar1;
  HWND pHVar2;
  int iVar3;
  tagPOINT local_1c;
  tagRECT local_14;
  
  switch(param_1) {
  case 0x200:
    pHVar2 = GetCapture();
    if (pHVar2 == *(HWND *)((int)this + 4)) {
      local_1c.x = param_3 & 0xffff;
      local_1c.y = param_3 >> 0x10;
      ClientToScreen(*(HWND *)((int)this + 4),&local_1c);
      GetWindowRect(*(HWND *)((int)this + 4),&local_14);
      pt.y = local_1c.y;
      pt.x = local_1c.x;
      BVar1 = PtInRect(&local_14,pt);
      if (BVar1 == 0) {
        FUN_0047024b(this,0);
      }
      else {
        FUN_0047024b(this,1);
      }
    }
    break;
  case 0x201:
  case 0x204:
    pHVar2 = GetCapture();
    if (pHVar2 != *(HWND *)((int)this + 4)) {
      SetCapture(*(HWND *)((int)this + 4));
      FUN_0047024b(this,1);
    }
    break;
  case 0x202:
  case 0x205:
    pHVar2 = GetCapture();
    if (pHVar2 == *(HWND *)((int)this + 4)) {
      iVar3 = FUN_00472840((int)this);
      if (iVar3 != 0) {
        FUN_0047024b(this,0);
        FUN_0040bef7(*(HWND *)((int)this + 4),*(uint *)((int)this + 0x10),1,0);
      }
      ReleaseCapture();
    }
    break;
  case 0x215:
    if (*(uint *)((int)this + 4) != param_3) {
      FUN_0047024b(this,0);
    }
  }
  (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return;
}

