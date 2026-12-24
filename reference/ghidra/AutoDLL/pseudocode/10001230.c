/* Ghidra pseudocode, not original source. Address: 10001230 */


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined4 FUN_10001230(void)

{
  HWND hWnd;
  HMODULE pHVar1;
  uint extraout_EAX;
  BOOL BVar2;
  uint extraout_EAX_00;
  int extraout_EDX;
  uint extraout_EDX_00;
  uint uVar3;
  char *pcVar4;
  DWORD local_14;
  HWND local_10;
  undefined4 local_c;
  uint local_8;
  
  FUN_10001b50();
  pcVar4 = "GetTickCount";
  pHVar1 = GetModuleHandleW(L"kernel32.dll");
  DAT_1001e9a4 = GetProcAddress(pHVar1,pcVar4);
  pcVar4 = "Sleep";
  pHVar1 = GetModuleHandleW(L"kernel32.dll");
  DAT_1001e9a8 = GetProcAddress(pHVar1,pcVar4);
  pHVar1 = GetModuleHandleW(L"user32.dll");
  DAT_1001e9ac = GetProcAddress(pHVar1,"SetTimer");
  DAT_1001e9b0 = GetProcAddress(pHVar1,"KillTimer");
  if ((((DAT_1001e9a4 != (FARPROC)0x0) && (DAT_1001e9a8 != (FARPROC)0x0)) &&
      (DAT_1001e9ac != (FARPROC)0x0)) && (DAT_1001e9b0 != (FARPROC)0x0)) {
    _DAT_1001e9e4 = (*DAT_1001e9a4)();
    _DAT_1001e9ec = 0;
    _DAT_1001e9e8 = _DAT_1001e9e4;
    FUN_10001590();
    GetTickCount64();
    uVar3 = extraout_EAX + 1000;
    local_8 = extraout_EDX + (uint)(0xfffffc17 < extraout_EAX);
    do {
      local_14 = GetCurrentProcessId();
      local_10 = (HWND)0x0;
      local_c = 0xffffffff;
      EnumWindows(FUN_100013d0,(LPARAM)&local_14);
      hWnd = local_10;
      if (local_10 != (HWND)0x0) {
        if (local_10 != DAT_1001eef8) {
          if (DAT_1001eef8 != (HWND)0x0) {
            BVar2 = IsWindow(DAT_1001eef8);
            if ((BVar2 != 0) && (DAT_1001eefc != 0)) {
              SetWindowLongW(DAT_1001eef8,-4,DAT_1001eefc);
            }
          }
          DAT_1001eef8 = hWnd;
          DAT_1001eefc = SetWindowLongW(hWnd,-4,0x10001cd0);
          PostMessageW(hWnd,0x85a1,0,0);
        }
        PostMessageW(hWnd,0x85a1,0,0);
      }
      GetTickCount64();
      if ((local_8 <= extraout_EDX_00) &&
         ((extraout_EDX_00 != local_8 || (uVar3 <= extraout_EAX_00)))) {
        FUN_10001590();
        uVar3 = extraout_EAX_00 + 1000;
        local_8 = extraout_EDX_00 + (0xfffffc17 < extraout_EAX_00);
      }
      Sleep(0xfa);
    } while( true );
  }
  return 1;
}

