/* Ghidra pseudocode, not original source. Address: 10001ff0 */


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void __cdecl FUN_10001ff0(int *param_1)

{
  BOOL BVar1;
  WPARAM wParam;
  uint uVar2;
  int iVar3;
  uint uVar4;
  LPVOID lpBaseAddress;
  HANDLE hProcess;
  LPCVOID pvVar5;
  _locale_t unaff_EDI;
  LPCWSTR lpText;
  byte *lpBuffer;
  SIZE_T nSize;
  UINT uType;
  SIZE_T *lpNumberOfBytesWritten;
  SIZE_T local_34;
  wint_t *local_30;
  byte local_2c [4];
  undefined4 local_28;
  undefined4 local_24;
  undefined4 local_20;
  undefined4 local_1c;
  undefined4 local_18;
  undefined4 local_14;
  undefined4 local_10;
  undefined4 local_c;
  uint local_8;
  
  local_8 = DAT_1001e040 ^ (uint)&stack0xfffffffc;
  if ((((param_1 == (int *)0x0) || (BVar1 = IsWindow((HWND)param_1[2]), BVar1 == 0)) ||
      (wParam = SendMessageW((HWND)param_1[2],0x188,0,0), (int)wParam < 0)) ||
     ((uVar2 = SendMessageW((HWND)param_1[2],0x199,wParam,0), (int)uVar2 < 0 || (0x34 < uVar2)))) {
    uVar2 = 0xffffffff;
  }
  if (-1 < (int)uVar2) {
    local_28 = 0;
    local_24 = 0;
    local_20 = 0;
    local_1c = 0;
    local_18 = 0;
    local_14 = 0;
    local_10 = 0;
    local_c = 0;
    iVar3 = GetWindowTextW((HWND)param_1[3],(LPWSTR)&local_28,0x10);
    if ((0 < iVar3) && (iVar3 = FID_conflict___iswdigit_l((wint_t)local_28), iVar3 != 0)) {
      local_30 = (wint_t *)0x0;
      local_34 = FUN_10008d94(&local_28,&local_30,10);
      for (; local_30 != (wint_t *)0x0; local_30 = local_30 + 1) {
        if ((*local_30 == 0) || (iVar3 = FID_conflict___iswspace_l(*local_30,unaff_EDI), iVar3 == 0)
           ) {
          if ((local_30 != (wint_t *)0x0) && ((*local_30 == 0 && (local_34 < 0x20)))) {
            local_2c[0] = (byte)local_34;
            if (((char)param_1[1] != '\0') && (uVar2 < 0x35)) {
              pvVar5 = (LPCVOID)(*param_1 + 0xabfa1 + uVar2 * 0x1b);
              uVar4 = FUN_10002a90(pvVar5,(LPCVOID)0x1);
              lpBaseAddress = (LPVOID)(-(uint)((uVar4 & 0xff) != 0) & (uint)pvVar5);
              if ((lpBaseAddress != (LPVOID)0x0) && (local_2c[0] < 0x20)) {
                lpNumberOfBytesWritten = &local_34;
                local_34 = 0;
                nSize = 1;
                lpBuffer = local_2c;
                hProcess = GetCurrentProcess();
                BVar1 = WriteProcessMemory(hProcess,lpBaseAddress,lpBuffer,nSize,
                                           lpNumberOfBytesWritten);
                if ((BVar1 != 0) && (local_34 == 1)) {
                  FUN_100028c0(param_1,uVar2);
                  FUN_10002d20(param_1);
                  BVar1 = IsWindow((HWND)param_1[7]);
                  if (BVar1 == 0) {
                    return;
                  }
                  SetWindowTextW((HWND)param_1[7],
                                 L"已应用。重新选择单位后即可看到新的攻击范围。"
                                );
                  return;
                }
              }
            }
            uType = 0x10;
            lpText = L"无法写入正在运行的兵种表。";
            goto LAB_100020dd;
          }
          break;
        }
      }
    }
  }
  uType = 0x30;
  lpText = L"请输入 0 到 31 之间的整数。";
LAB_100020dd:
  MessageBoxW(DAT_1001ef08,lpText,L"编辑器",uType);
  return;
}

