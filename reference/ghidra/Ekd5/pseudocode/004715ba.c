/* Ghidra pseudocode, not original source. Address: 004715ba */

void __cdecl
FUN_004715ba(HDC param_1,HWND param_2,COLORREF param_3,DWORD param_4,int param_5,LONG *param_6)

{
  bool bVar1;
  int iVar2;
  BOOL BVar3;
  LRESULT LVar4;
  undefined3 extraout_var;
  DWORD DVar5;
  UINT local_64;
  ICONINFO local_60;
  undefined1 local_4c [4];
  int local_48;
  int local_44;
  int local_34;
  int local_30;
  HICON local_2c;
  tagRECT local_28;
  HRGN local_18;
  CHAR local_14 [8];
  int local_c;
  uint local_8;
  
  local_8 = GetWindowLongA(param_2,-0x10);
  GetClassNameA(param_2,local_14,8);
  iVar2 = __strcmpi(local_14,s_BUTTON_0048e7bc);
  if (iVar2 == 0) {
    FUN_004719b4(param_1,param_2,param_3,param_4,param_5,(undefined4 *)0x0,param_6);
  }
  else {
    iVar2 = __strcmpi(local_14,s_STATIC_0048e7c4);
    if (iVar2 == 0) {
      local_c = 0;
      BVar3 = IsWindowEnabled(param_2);
      if (BVar3 == 0) {
        local_c = 1;
      }
      switch(local_8 & 0x1f) {
      case 7:
      case 8:
      case 9:
      case 0x12:
        local_c = 0;
        break;
      default:
        local_c = 1;
        break;
      case 0xe:
        LVar4 = SendMessageA(param_2,0x173,0,0);
        if (LVar4 == 0) {
          local_c = 1;
        }
        break;
      case 0xf:
        LVar4 = SendMessageA(param_2,0x173,3,0);
        if (LVar4 == 0) {
          local_c = 1;
        }
      }
      if ((local_c != 0) &&
         (iVar2 = FUN_004710c8(param_1,param_2,param_3,(LONG *)0x0,param_5,param_6), iVar2 != 0)) {
        switch(local_8 & 0x1f) {
        case 3:
          local_2c = (HICON)SendMessageA(param_2,0x173,1,0);
          GetClientRect(param_2,&local_28);
          GetIconInfo(local_2c,&local_60);
          GetObjectA(local_60.hbmColor,0x18,local_4c);
          DeleteObject(local_60.hbmMask);
          DeleteObject(local_60.hbmColor);
          local_30 = 0;
          local_34 = 0;
          if ((local_8 & 0x600) == 0x200) {
            local_30 = ((local_28.right - local_28.left) - local_48) / 2;
            local_34 = ((local_28.bottom - local_28.top) - local_44) / 2;
          }
          else if ((local_8 & 0x600) == 0x400) {
            local_30 = local_28.right - local_48;
            local_34 = local_28.bottom - local_44;
          }
          BVar3 = IsWindowEnabled(param_2);
          if (BVar3 == 0) {
            DeleteObject(local_60.hbmMask);
            DeleteObject(local_60.hbmColor);
            DrawStateA(param_1,(HBRUSH)0x0,(DRAWSTATEPROC)0x0,(LPARAM)local_2c,0,local_30,local_34,
                       local_48,local_44,0x23);
          }
          else {
            DrawIcon(param_1,local_30,local_34,local_2c);
          }
          break;
        case 4:
        case 5:
        case 6:
        case 0xe:
        case 0xf:
          break;
        default:
          local_64 = 0;
          switch(local_8 & 0xf) {
          case 0:
            local_64 = 0x10;
            break;
          case 1:
            local_64 = 0x11;
            break;
          case 2:
            local_64 = 0x12;
            break;
          case 0xc:
            local_64 = 0;
          }
          bVar1 = FUN_0040b0b8((int *)&DAT_00492e20);
          if (CONCAT31(extraout_var,bVar1) == 0) {
            FUN_004714e4(param_1,param_2,local_64,param_4,(LONG *)0x0,(LPDRAWTEXTPARAMS)0x0,0);
          }
          else {
            DVar5 = GetSysColor(0xf);
            FUN_004714e4(param_1,param_2,local_64,param_4,(LONG *)0x0,(LPDRAWTEXTPARAMS)0x0,
                         (uint)(param_3 == DVar5));
          }
        }
        local_18 = CreateRectRgn(0,0,0,0);
        SelectClipRgn(param_1,local_18);
        DeleteObject(local_18);
      }
    }
  }
  return;
}

