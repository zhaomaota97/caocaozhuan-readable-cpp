/* Ghidra pseudocode, not original source. Address: 100028c0 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_100028c0(int *param_1,WPARAM param_2)

{
  LPCSTR lpsz;
  BOOL BVar1;
  uint uVar2;
  int iVar3;
  WPARAM wParam;
  int lParam;
  int local_250;
  uint local_24c;
  undefined2 ***local_248 [96];
  undefined2 ***local_c8 [48];
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  if ((param_1 != (int *)0x0) && (BVar1 = IsWindow((HWND)param_1[2]), BVar1 != 0)) {
    SendMessageW((HWND)param_1[2],0x184,0,0);
    lParam = 0;
    local_24c = 0x8bea8;
    local_250 = 0;
    do {
      _memset(local_c8,0,0xc0);
      _memset(local_248,0,0x180);
      if ((char)param_1[1] == '\0') {
LAB_100029a8:
        FUN_10002eb0(local_c8,(undefined2 ****)0x60,0x10016348);
      }
      else {
        iVar3 = *param_1;
        uVar2 = FUN_10002a90((undefined4 *)(iVar3 + local_24c),(LPCVOID)0x4);
        if (((((char)uVar2 == '\0') || (lpsz = *(LPCSTR *)(iVar3 + local_24c), lpsz == (LPCSTR)0x0))
            || (uVar2 = FUN_10002a90(lpsz,(LPCVOID)0x1), (char)uVar2 == '\0')) ||
           ((BVar1 = IsBadStringPtrA(lpsz,0x80), BVar1 != 0 ||
            (iVar3 = MultiByteToWideChar(0x3a8,0,lpsz,-1,(LPWSTR)local_c8,0x60), iVar3 < 1))))
        goto LAB_100029a8;
      }
      if ((char)param_1[1] != '\0') {
        FUN_10002a90((LPCVOID)(*param_1 + local_250 + 0xabfa1),(LPCVOID)0x1);
      }
      FUN_10001fc0(local_248,0x10016358);
      wParam = SendMessageW((HWND)param_1[2],0x180,0,(LPARAM)local_248);
      if (-1 < (int)wParam) {
        SendMessageW((HWND)param_1[2],0x19a,wParam,lParam);
      }
      lParam = lParam + 1;
      local_250 = local_250 + 0x1b;
      local_24c = local_24c + 4;
    } while (local_24c < 0x8bf7c);
    if (((int)param_2 < 0) || (0x34 < param_2)) {
      param_2 = 0;
    }
    SendMessageW((HWND)param_1[2],0x186,param_2,0);
  }
  return;
}

