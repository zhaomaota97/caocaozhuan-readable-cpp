/* Ghidra pseudocode, not original source. Address: 10002d20 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_10002d20(int *param_1)

{
  BOOL BVar1;
  WPARAM wParam;
  uint uVar2;
  undefined2 ***local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  if (((param_1 != (int *)0x0) && (BVar1 = IsWindow((HWND)param_1[2]), BVar1 != 0)) &&
     (wParam = SendMessageW((HWND)param_1[2],0x188,0,0), -1 < (int)wParam)) {
    uVar2 = SendMessageW((HWND)param_1[2],0x199,wParam,0);
    if (((int)uVar2 < 0) || (0x34 < uVar2)) {
      uVar2 = 0xffffffff;
    }
    if (-1 < (int)uVar2) {
      local_28 = (undefined2 ***)0x0;
      local_24 = 0;
      local_20 = 0;
      local_1c = 0;
      local_18 = 0;
      local_14 = 0;
      local_10 = 0;
      local_c = 0;
      if (((char)param_1[1] != '\0') && (uVar2 < 0x35)) {
        FUN_10002a90((LPCVOID)(*param_1 + 0xabfa1 + uVar2 * 0x1b),(LPCVOID)0x1);
      }
      FUN_10001f90(&local_28,0x10016380);
      SetWindowTextW((HWND)param_1[3],(LPCWSTR)&local_28);
      SendMessageW((HWND)param_1[3],0xb1,0,-1);
    }
  }
  return;
}

