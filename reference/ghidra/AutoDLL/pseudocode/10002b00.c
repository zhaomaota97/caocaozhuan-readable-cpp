/* Ghidra pseudocode, not original source. Address: 10002b00 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_10002b00(HWND param_1,HINSTANCE param_2)

{
  ATOM AVar1;
  BOOL BVar2;
  DWORD DVar3;
  undefined4 *_Dst;
  HMODULE pHVar4;
  int X;
  HWND hWnd;
  int Y;
  WNDCLASSEXW local_50;
  int local_20;
  int local_1c;
  tagRECT local_18;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  if ((DAT_1001ef08 != (HWND)0x0) && (BVar2 = IsWindow(DAT_1001ef08), BVar2 != 0)) {
    ShowWindow(DAT_1001ef08,1);
    SetForegroundWindow(DAT_1001ef08);
    return;
  }
  DAT_1001ef0c = param_2;
  if (DAT_1001ef10 == '\0') {
    local_50.style = 0;
    local_50.cbClsExtra = 0;
    local_50.cbWndExtra = 0;
    local_50.hIcon = (HICON)0x0;
    local_50.hCursor = (HCURSOR)0x0;
    local_50.hbrBackground = (HBRUSH)0x0;
    local_50.lpszMenuName = (LPCWSTR)0x0;
    local_50.lpszClassName = (LPCWSTR)0x0;
    local_50.hIconSm = (HICON)0x0;
    local_50.cbSize = 0x30;
    local_50.lpfnWndProc = FUN_10002570;
    local_50.hInstance = param_2;
    local_50.hCursor = LoadCursorW((HINSTANCE)0x0,(LPCWSTR)0x7f00);
    local_50.hIcon = LoadIconW((HINSTANCE)0x0,(LPCWSTR)0x7f00);
    local_50.hbrBackground = (HBRUSH)0x10;
    local_50.lpszClassName = L"CaocaoClassRangeEditor";
    AVar1 = RegisterClassExW(&local_50);
    if ((AVar1 == 0) && (DVar3 = GetLastError(), DVar3 != 0x582)) {
      return;
    }
    DAT_1001ef10 = '\x01';
  }
  _Dst = (undefined4 *)FUN_10002f39(0x58);
  if (_Dst != (undefined4 *)0x0) {
    _memset(_Dst,0,0x58);
    pHVar4 = GetModuleHandleW(L"Ekd5.exe");
    *_Dst = pHVar4;
    *(bool *)(_Dst + 1) = pHVar4 != (HMODULE)0x0;
    X = -0x80000000;
    local_18.left = 0;
    Y = -0x80000000;
    local_18.top = 0;
    local_18.right = 0;
    local_18.bottom = 0;
    if (param_1 != (HWND)0x0) {
      BVar2 = GetWindowRect(param_1,&local_18);
      if (BVar2 == 0) {
        X = -0x80000000;
        Y = -0x80000000;
      }
      else {
        X = ((local_18.right - local_18.left) + -0x26c) / 2 + local_18.left;
        Y = ((local_18.bottom - local_18.top) + -0x21c) / 2 + local_18.top;
        local_20 = Y;
        local_1c = X;
      }
    }
    hWnd = CreateWindowExW(1,L"CaocaoClassRangeEditor",L"编辑器 - 兵种攻击范围",0xc80000,X,
                           Y,0x26c,0x21c,param_1,(HMENU)0x0,param_2,_Dst);
    if (hWnd == (HWND)0x0) {
      FUN_10002f2b(_Dst);
      return;
    }
    DAT_1001ef08 = hWnd;
    ShowWindow(hWnd,1);
    UpdateWindow(hWnd);
  }
  return;
}

