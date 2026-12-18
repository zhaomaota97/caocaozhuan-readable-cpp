/* Ghidra pseudocode, not original source. Address: 0045d85d */

void __thiscall FUN_0045d85d(void *this,uint param_1)

{
  bool bVar1;
  int iVar2;
  undefined4 uVar3;
  undefined3 extraout_var;
  HWND pHVar4;
  BOOL BVar5;
  uint local_20;
  tagPOINT local_1c;
  tagRECT local_14;
  
  iVar2 = FUN_0045f7f0(this,param_1);
  if (iVar2 == 0) {
    if (*(uint *)((int)this + 0x108) < *(uint *)((int)this + 0x10c)) {
      FUN_0047467a(&DAT_004b69b0,0xf,1);
      FUN_0045f810(this,param_1,1);
      *(byte *)((int)this + *(int *)((int)this + 0x108) + 0x28) = (byte)param_1;
      FUN_0045cd34(this,*(uint *)((int)this + 0x108));
      *(int *)((int)this + 0x108) = *(int *)((int)this + 0x108) + 1;
    }
  }
  else {
    FUN_0047467a(&DAT_004b69b0,1,1);
    FUN_0045f810(this,param_1,0);
    local_20 = FUN_0045d305(this,param_1);
    if (local_20 == 0xff) {
      return;
    }
    for (; local_20 < *(int *)((int)this + 0x108) - 1U; local_20 = local_20 + 1) {
      *(undefined1 *)((int)this + local_20 + 0x28) = *(undefined1 *)((int)this + local_20 + 0x29);
      FUN_0045cd34(this,local_20);
    }
    iVar2 = FUN_0047fa9e(*(uint *)((int)this + 0x108),1);
    *(int *)((int)this + 0x108) = iVar2;
    *(undefined1 *)((int)this + *(int *)((int)this + 0x108) + 0x28) = 0xff;
    FUN_0045cca0(this,*(uint *)((int)this + 0x108));
  }
  FUN_0045daa5((int)this);
  FUN_0045ce6d(this,param_1);
  GetCursorPos(&local_1c);
  GetWindowRect(DAT_004b5fe8,&local_14);
  if ((((local_1c.x < local_14.left) || (local_14.right <= local_1c.x)) ||
      (local_1c.y < local_14.top)) || (local_14.bottom <= local_1c.y)) {
    ScreenToClient(DAT_004b5fec,&local_1c);
    param_1._0_1_ = FUN_0045c614(this,local_1c.x,local_1c.y);
  }
  else {
    ScreenToClient(DAT_004b5fe8,&local_1c);
    uVar3 = FUN_0045c57a(this,local_1c.x,local_1c.y);
    param_1._0_1_ = (byte)uVar3;
  }
  FUN_0045cae9(this,(byte)param_1);
  if ((*(int *)((int)this + 0x108) == 0) ||
     (bVar1 = FUN_0045c0ee((int)this), CONCAT31(extraout_var,bVar1) == 0)) {
    BVar5 = 0;
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 0x88),1);
    EnableWindow(pHVar4,BVar5);
  }
  else {
    BVar5 = 1;
    pHVar4 = GetDlgItem(*(HWND *)((int)this + 0x88),1);
    EnableWindow(pHVar4,BVar5);
  }
  return;
}

