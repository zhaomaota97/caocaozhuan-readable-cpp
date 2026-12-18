/* Ghidra pseudocode, not original source. Address: 004640cd */

void __fastcall FUN_004640cd(int *param_1)

{
  LRESULT LVar1;
  int iVar2;
  int nNumber;
  int nNumerator;
  int nDenominator;
  int local_2c;
  int local_28;
  uint local_24;
  int local_20;
  WPARAM local_18;
  tagRECT local_14;
  
  local_20 = 0;
  local_28 = 0;
  for (local_18 = 0; (int)local_18 < (int)(uint)*(byte *)(param_1 + 5); local_18 = local_18 + 1) {
    LVar1 = SendMessageA((HWND)param_1[4],0x101d,local_18,0);
    local_20 = local_20 + LVar1;
    iVar2 = (**(code **)(*param_1 + 0x14))(local_18);
    local_28 = local_28 + iVar2;
  }
  GetClientRect((HWND)param_1[4],&local_14);
  if (local_20 != local_14.right - local_14.left) {
    ShowWindow((HWND)param_1[4],0);
    for (; iVar2 = (local_14.right - local_14.left) - local_20, iVar2 != 0;
        local_20 = local_20 + iVar2) {
      local_2c = local_14.right - local_14.left;
      local_18 = (WPARAM)*(byte *)(param_1 + 5);
      while (local_18 = local_18 - 1, -1 < (int)local_18) {
        nNumerator = local_14.right - local_14.left;
        nDenominator = local_28;
        nNumber = (**(code **)(*param_1 + 0x14))(local_18);
        local_24 = MulDiv(nNumber,nNumerator,nDenominator);
        local_2c = local_2c - local_24;
        if (local_18 == 0) {
          local_24 = local_24 + local_2c;
        }
        SendMessageA((HWND)param_1[4],0x101e,local_18,local_24 & 0xffff);
      }
      GetClientRect((HWND)param_1[4],&local_14);
    }
    ShowWindow((HWND)param_1[4],5);
  }
  return;
}

