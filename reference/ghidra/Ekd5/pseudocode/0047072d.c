/* Ghidra pseudocode, not original source. Address: 0047072d */

void __fastcall FUN_0047072d(int param_1)

{
  undefined1 uVar1;
  undefined3 extraout_var;
  undefined3 extraout_var_00;
  int *piVar2;
  HWND hWnd;
  tagRECT *lpRect;
  int local_38 [2];
  int local_30;
  int local_2c;
  int local_28;
  int local_24;
  int local_20;
  tagRECT local_1c;
  int local_c;
  int local_8;
  
  *(undefined4 *)(param_1 + 0xc) = 3;
  *(undefined4 *)(param_1 + 0x10) = 6;
  *(undefined4 *)(param_1 + 0x14) = 0;
  *(undefined4 *)(param_1 + 0x18) = 0;
  for (local_20 = 0; local_20 < 0x68; local_20 = local_20 + 1) {
    uVar1 = FUN_00409600((int)(&DAT_004a1140 + local_20 * 0x19));
    if (CONCAT31(extraout_var,uVar1) != 0) {
      FUN_004701fb((void *)(param_1 + 0x1c + *(int *)(param_1 + 0x18) * 0x34),
                   *(int *)(param_1 + 0x18) + 1,local_20,*(HWND *)(param_1 + 4));
      uVar1 = FUN_00470664(param_1 + 0x1c + *(int *)(param_1 + 0x18) * 0x34);
      if (CONCAT31(extraout_var_00,uVar1) != 0) {
        *(int *)(param_1 + 0x14) = *(int *)(param_1 + 0x14) + 1;
      }
      *(int *)(param_1 + 0x18) = *(int *)(param_1 + 0x18) + 1;
    }
  }
  SetScrollPos(*(HWND *)(param_1 + 4),1,0,0);
  GetWindowRect(*(HWND *)(param_1 + 4),&local_1c);
  local_30 = local_1c.right - local_1c.left;
  local_2c = local_1c.bottom - local_1c.top;
  FUN_00461b6a(*(HWND *)(param_1 + 4),&local_1c);
  local_30 = local_30 - (local_1c.right - local_1c.left);
  local_2c = local_2c - (local_1c.bottom - local_1c.top);
  piVar2 = FUN_00470431((void *)(param_1 + 0x1c),local_38);
  local_c = *piVar2;
  local_8 = piVar2[1];
  local_30 = local_30 + local_c * *(int *)(param_1 + 0xc);
  local_2c = local_2c + local_8 * *(int *)(param_1 + 0x10);
  lpRect = &local_1c;
  hWnd = GetParent(*(HWND *)(param_1 + 4));
  GetWindowRect(hWnd,lpRect);
  local_24 = ((local_1c.left + local_1c.right) - local_30) / 2;
  local_28 = ((local_1c.top + local_1c.bottom) - local_2c) / 2;
  MoveWindow(*(HWND *)(param_1 + 4),local_24,local_28,local_30,local_2c,0);
  return;
}

