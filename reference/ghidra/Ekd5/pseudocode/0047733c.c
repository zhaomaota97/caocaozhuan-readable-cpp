/* Ghidra pseudocode, not original source. Address: 0047733c */

byte __cdecl FUN_0047733c(HWND param_1)

{
  POINT Point;
  POINT pt;
  HWND pHVar1;
  BOOL BVar2;
  byte bVar3;
  tagRECT *ptVar4;
  int local_48 [3];
  tagPOINT local_3c;
  tagRECT local_34;
  RECT local_24;
  int local_14 [3];
  HWND local_8;
  
  GetCursorPos(&local_3c);
  local_48[0] = 0x56f;
  local_48[1] = 0x572;
  local_48[2] = 0x575;
  local_14[0] = 0x579;
  local_14[1] = 0x578;
  local_14[2] = 0x57a;
  Point.y = local_3c.y;
  Point.x = local_3c.x;
  local_8 = WindowFromPoint(Point);
  if ((local_8 == param_1) || (pHVar1 = GetParent(local_8), pHVar1 == param_1)) {
    for (bVar3 = 0; bVar3 < 3; bVar3 = bVar3 + 1) {
      ptVar4 = &local_34;
      pHVar1 = GetDlgItem(param_1,local_48[bVar3]);
      GetWindowRect(pHVar1,ptVar4);
      local_24.left = local_34.left;
      local_24.top = local_34.top;
      ptVar4 = &local_34;
      pHVar1 = GetDlgItem(param_1,local_14[bVar3]);
      GetWindowRect(pHVar1,ptVar4);
      local_24.right = local_34.right;
      local_24.bottom = local_34.bottom;
      pt.y = local_3c.y;
      pt.x = local_3c.x;
      BVar2 = PtInRect(&local_24,pt);
      if (BVar2 != 0) {
        return bVar3;
      }
    }
  }
  return 0xff;
}

