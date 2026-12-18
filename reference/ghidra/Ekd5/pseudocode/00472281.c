/* Ghidra pseudocode, not original source. Address: 00472281 */

void __cdecl FUN_00472281(HWND param_1,int param_2,int param_3)

{
  LPARAM lParam;
  uint uVar1;
  int iVar2;
  int iVar3;
  BOOL BVar4;
  WPARAM local_58;
  undefined4 local_48 [5];
  uint *local_34;
  undefined4 local_2c;
  uint local_24 [4];
  tagRECT local_14;
  
  SendMessageA(param_1,0x132b,0,0x40006);
  lParam = FUN_0045f670((undefined4 *)&DAT_00492e1c);
  SendMessageA(param_1,0x1303,0,lParam);
  local_48[2] = 3;
  local_48[0] = 0;
  local_48[1] = 2;
  local_34 = local_24;
  for (local_58 = 0; (int)local_58 < 2; local_58 = local_58 + 1) {
    FUN_00481190(local_24,*(uint **)(param_2 + local_58 * 4));
    local_2c = local_48[local_58];
    SendMessageA(param_1,0x1307,local_58,(LPARAM)(local_48 + 2));
  }
  FUN_00461b6a(param_1,&local_14);
  SendMessageA(param_1,0x1328,0,(LPARAM)&local_14);
  uVar1 = GetDialogBaseUnits();
  iVar2 = ((int)(uVar1 & 0xffff) >> 2) + -2;
  iVar3 = ((int)(uVar1 >> 0x10) >> 3) + -1;
  for (local_58 = 0; (int)local_58 < 2; local_58 = local_58 + 1) {
    BVar4 = IsWindow(*(HWND *)(param_3 + local_58 * 4));
    if (BVar4 != 0) {
      SetWindowPos(*(HWND *)(param_3 + local_58 * 4),(HWND)0x0,local_14.left + -1 + iVar2,
                   local_14.top + iVar3,(local_14.right - local_14.left) + iVar2 * -2 + 1,
                   (local_14.bottom - local_14.top) + iVar3 * -2 + 1,0xc);
    }
  }
  return;
}

