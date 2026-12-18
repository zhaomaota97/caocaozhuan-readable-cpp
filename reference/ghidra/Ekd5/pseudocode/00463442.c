/* Ghidra pseudocode, not original source. Address: 00463442 */

undefined4 __thiscall FUN_00463442(void *this,int param_1,HDC param_2,undefined4 param_3)

{
  BOOL BVar1;
  int cx;
  int iVar2;
  DWORD color;
  HBRUSH hbr;
  undefined4 uVar3;
  UINT uFlags;
  tagRECT local_58;
  HICON local_48;
  tagPAINTSTRUCT local_44;
  
  if (param_1 == 10) {
    InvalidateRect(*(HWND *)((int)this + 8),(RECT *)0x0,1);
  }
  else {
    if (param_1 == 0xf) {
      BeginPaint(*(HWND *)((int)this + 8),&local_44);
      if (*(int *)((int)this + 0xc) != 0) {
        BVar1 = IsWindowEnabled(*(HWND *)((int)this + 8));
        if (BVar1 == 0) {
          local_48 = (HICON)FUN_0040b80c((undefined4 *)((int)this + 0xc));
          uFlags = 0x23;
          iVar2 = FUN_0040b7bc((undefined4 *)((int)this + 0xc));
          cx = FUN_0040b78d((undefined4 *)((int)this + 0xc));
          DrawStateA(local_44.hdc,(HBRUSH)0x0,(DRAWSTATEPROC)0x0,(LPARAM)local_48,0,0,0,cx,iVar2,
                     uFlags);
          DestroyIcon(local_48);
        }
        else {
          FUN_0040b75f((void *)((int)this + 0xc),local_44.hdc,0,0);
        }
      }
      EndPaint(*(HWND *)((int)this + 8),&local_44);
      return 0;
    }
    if (param_1 == 0x14) {
      iVar2 = FUN_0047109e(param_2,*(HWND *)((int)this + 8),(LONG *)0x0,1,(LONG *)0x0);
      if (iVar2 == 0) {
        color = GetSysColor(0xf);
        hbr = CreateSolidBrush(color);
        GetClientRect(*(HWND *)((int)this + 8),&local_58);
        FillRect(param_2,&local_58,hbr);
        DeleteObject(hbr);
      }
      return 0;
    }
  }
  uVar3 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  return uVar3;
}

