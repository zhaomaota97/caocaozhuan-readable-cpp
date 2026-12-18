/* Ghidra pseudocode, not original source. Address: 00475264 */

undefined4 FUN_00475264(HINSTANCE param_1,int param_2)

{
  ATOM AVar1;
  BOOL BVar2;
  undefined4 uVar3;
  int iVar4;
  int local_70;
  int local_6c;
  int local_68;
  int local_5c;
  int local_58;
  int local_54;
  int local_50;
  int local_4c;
  int local_48;
  HWND local_44;
  HDC local_40;
  WNDCLASSA local_3c;
  HWND local_14;
  int local_10;
  int local_c;
  int local_8;
  
  local_14 = FindWindowA(&DAT_0048e848,(LPCSTR)0x0);
  if (local_14 == (HWND)0x0) {
    DAT_004b6a60 = param_1;
    local_40 = GetDC((HWND)0x0);
    if (local_40 != (HDC)0x0) {
      local_4c = GetDeviceCaps(local_40,0xc);
      ReleaseDC((HWND)0x0,local_40);
      if (local_4c < 8) {
        FUN_00474bd7(&DAT_0048e964);
        return 0;
      }
    }
    if (param_2 == 0) {
      local_3c.style = 0x100b;
      local_3c.lpfnWndProc = FUN_00474e57;
      local_3c.cbWndExtra = 0;
      local_3c.cbClsExtra = 0;
      local_3c.hInstance = param_1;
      local_3c.hIcon = LoadIconA(param_1,(LPCSTR)0x89);
      local_3c.hCursor = (HCURSOR)0x0;
      local_3c.hbrBackground = (HBRUSH)0x6;
      local_3c.lpszMenuName = s_APPMENU_0048e980;
      local_3c.lpszClassName = &DAT_0048e848;
      AVar1 = RegisterClassA(&local_3c);
      if (AVar1 == 0) {
        return 0;
      }
    }
    FUN_0047ec2b(&local_c,&local_8);
    if ((local_c < 0x280) || (local_8 < 0x188)) {
      FUN_00474bd7(&DAT_0048e988);
      uVar3 = 0;
    }
    else {
      local_48 = (((int)(local_c + (local_c >> 0x1f & 0xfU)) >> 4) + 1) * 0x10;
      local_10 = (((int)(local_8 + (local_8 >> 0x1f & 0xfU)) >> 4) + 1) * 0x10;
      if (local_10 < 0x1e0) {
        local_10 = 0x1e0;
      }
      FUN_0047b410(local_48,local_10);
      DAT_004b6a68 = CreateWindowExA(0,&DAT_0048e848,&DAT_0048e848,0x23f0000,-0x80000000,-0x80000000
                                     ,-0x80000000,-0x80000000,(HWND)0x0,(HMENU)0x0,param_1,
                                     (LPVOID)0x0);
      if (DAT_004b6a68 == (HWND)0x0) {
        uVar3 = 0;
      }
      else {
        SystemParametersInfoA(0x30,0,&local_5c,0);
        local_68 = (((int)((local_54 - local_5c) + (local_54 - local_5c >> 0x1f & 0xfU)) >> 4) + 1)
                   * 0x10;
        local_6c = (((int)((local_50 - local_58) + (local_50 - local_58 >> 0x1f & 0xfU)) >> 4) + 1)
                   * 0x10;
        if (local_68 < 0x280) {
          local_68 = 0x280;
        }
        if (local_6c < 0x1e0) {
          local_6c = 0x1e0;
        }
        FUN_0047ca88(DAT_004b6a68,local_68,local_6c,1);
        FUN_0047b739(local_54 - local_5c,local_50 - local_58);
        FUN_0047cae3(0);
        if (DAT_0048e85c < local_10) {
          local_70 = DAT_0048e85c;
        }
        else {
          local_70 = local_10;
        }
        FUN_0047ec82(DAT_0048e858,local_70 + -0x28,0);
        iVar4 = FUN_00425c60();
        if (iVar4 == 0) {
          uVar3 = 0;
        }
        else {
          iVar4 = FUN_0045f8ce(DAT_004b6a60);
          if (iVar4 == 0) {
            uVar3 = 0;
          }
          else {
            iVar4 = FUN_00476894(DAT_004b6a68);
            if (iVar4 == 0) {
              SetTimer(DAT_004b6a68,999,500,(TIMERPROC)0x0);
              uVar3 = 1;
            }
            else {
              uVar3 = 0;
            }
          }
        }
      }
    }
  }
  else {
    BVar2 = IsIconic(local_14);
    if (BVar2 != 0) {
      SendMessageA(local_14,0x112,0xf120,0);
    }
    local_44 = GetLastActivePopup(local_14);
    BringWindowToTop(local_14);
    if (local_14 != local_44) {
      BringWindowToTop(local_44);
    }
    FUN_00474bd7(&DAT_0048e958);
    uVar3 = 0;
  }
  return uVar3;
}

