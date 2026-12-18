/* Ghidra pseudocode, not original source. Address: 00469b7e */

byte __fastcall FUN_00469b7e(int param_1)

{
  POINT Point;
  POINT pt;
  uint uVar1;
  HWND pHVar2;
  BOOL BVar3;
  byte bVar4;
  tagRECT *lpRect;
  tagPOINT local_20;
  HWND local_18;
  tagRECT local_14;
  
  GetCursorPos(&local_20);
  Point.y = local_20.y;
  Point.x = local_20.x;
  local_18 = WindowFromPoint(Point);
  while (uVar1 = GetWindowLongA(local_18,-0x10), (uVar1 & 0x40000000) == 0x40000000) {
    local_18 = GetParent(local_18);
  }
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),DAT_00486a60);
  BVar3 = IsWindowEnabled(pHVar2);
  if ((BVar3 == 0) || (local_18 != *(HWND *)(param_1 + 4))) {
    bVar4 = 3;
  }
  else {
    for (bVar4 = 0; bVar4 < 3; bVar4 = bVar4 + 1) {
      lpRect = &local_14;
      pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),(&DAT_00486a60)[bVar4]);
      GetWindowRect(pHVar2,lpRect);
      pt.y = local_20.y;
      pt.x = local_20.x;
      BVar3 = PtInRect(&local_14,pt);
      if (BVar3 != 0) {
        return bVar4;
      }
    }
  }
  return bVar4;
}

