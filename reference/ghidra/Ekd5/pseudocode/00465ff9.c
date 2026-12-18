/* Ghidra pseudocode, not original source. Address: 00465ff9 */

undefined8 __cdecl FUN_00465ff9(int param_1,HWND param_2,HWND param_3)

{
  ushort uVar1;
  uint uVar2;
  LRESULT LVar3;
  int iVar4;
  HWND pHVar5;
  undefined2 *puVar6;
  int iVar7;
  HWND hWndInsertAfter;
  int cx;
  int cy;
  tagRECT *lpRect;
  UINT uFlags;
  tagPOINT *lpPoint;
  tagRECT *local_74;
  tagPOINT local_6c;
  undefined4 local_64;
  undefined4 local_60;
  undefined4 local_5c;
  undefined4 local_58;
  undefined4 local_54;
  undefined4 local_50;
  undefined4 local_4c;
  undefined4 local_48;
  undefined4 local_44;
  tagRECT local_3c;
  undefined1 local_2c;
  byte bStack_2b;
  tagPOINT local_28;
  int local_20;
  int local_1c;
  int local_18;
  tagRECT local_14;
  
  local_18 = SendMessageA(param_3,0x1004,0,0);
  if (local_18 == 0) {
    local_64 = 0xf;
    local_58 = 0;
    local_54 = 0;
    local_5c = 0;
    local_50 = 0xffffffff;
    local_4c = 0x20;
    local_60 = 0;
    local_48 = 0xffffffff;
    local_44 = 0;
    SendMessageA(param_3,0x1007,0,(LPARAM)&local_64);
  }
  if (&stack0x00000000 == (undefined1 *)0x14) {
    local_74 = (tagRECT *)0x0;
  }
  else {
    local_14.left = 0;
    local_74 = &local_14;
  }
  LVar3 = SendMessageA(param_3,0x100e,0,(LPARAM)local_74);
  if (LVar3 != 0) {
    iVar4 = (int)(400 / (longlong)(local_14.bottom - local_14.top));
    ShowScrollBar(param_3,3,0);
    if (iVar4 < local_18) {
      local_18 = iVar4;
      ShowScrollBar(param_3,1,1);
    }
    if (local_18 < 5) {
      local_18 = 5;
    }
    GetClientRect(param_3,&local_3c);
    local_20 = (local_14.right - local_14.left) - (local_3c.right - local_3c.left);
    local_1c = (local_18 * (local_14.bottom - local_14.top) + local_14.top) -
               (local_3c.bottom - local_3c.top);
    GetWindowRect(param_2,&local_3c);
    SetWindowPos(param_2,(HWND)0x0,0,0,(local_3c.right - local_3c.left) + local_20,
                 (local_3c.bottom - local_3c.top) + local_1c,0xe);
    lpRect = &local_3c;
    pHVar5 = GetDlgItem(param_2,2);
    GetWindowRect(pHVar5,lpRect);
    local_6c.x = local_3c.left;
    local_6c.y = local_3c.top;
    ScreenToClient(param_2,&local_6c);
    uFlags = 0xd;
    cy = 0;
    cx = 0;
    iVar4 = local_6c.y + local_1c;
    iVar7 = local_6c.x + local_20;
    hWndInsertAfter = (HWND)0x0;
    pHVar5 = GetDlgItem(param_2,2);
    SetWindowPos(pHVar5,hWndInsertAfter,iVar7,iVar4,cx,cy,uFlags);
    GetWindowRect(param_3,&local_3c);
    SetWindowPos(param_3,(HWND)0x0,0,0,(local_3c.right - local_3c.left) + local_20,
                 (local_3c.bottom - local_3c.top) + local_1c,0xe);
  }
  if (local_18 == 0) {
    SendMessageA(param_3,0x1008,0,0);
  }
  puVar6 = (undefined2 *)FUN_00403360(param_1);
  local_2c = (undefined1)*puVar6;
  bStack_2b = (byte)((ushort)*puVar6 >> 8);
  iVar4 = FUN_00451a4f(0x4b4250);
  uVar1 = CONCAT11(bStack_2b,local_2c);
  iVar7 = FUN_00451a93(0x4b4250);
  local_28.x = iVar4 + ((uVar1 & 0xff) - iVar7 / 0x30) * 0x30;
  iVar4 = FUN_00451a60(0x4b4250);
  uVar2 = (uint)bStack_2b;
  iVar7 = FUN_00451aa4(0x4b4250);
  local_28.y = iVar4 + (uVar2 - iVar7 / 0x30) * 0x30;
  GetWindowRect(param_2,&local_14);
  iVar4 = FUN_00455e44(0x4b4250);
  if (local_28.x < iVar4 / 2) {
    local_28.x = local_28.x + 0x40;
  }
  else {
    local_28.x = local_28.x - ((local_14.right + 0x10) - local_14.left);
  }
  local_28.y = local_28.y - ((local_14.bottom - local_14.top) + -0x30) / 2;
  iVar7 = (local_28.y + local_14.bottom) - local_14.top;
  iVar4 = FUN_00455e6b(0x4b4250);
  if (iVar4 < iVar7) {
    local_28.y = FUN_00455e6b(0x4b4250);
    local_28.y = local_28.y - (local_14.bottom - local_14.top);
  }
  if (local_28.y < 0) {
    local_28.y = 0;
  }
  lpPoint = &local_28;
  pHVar5 = GetParent(param_2);
  ClientToScreen(pHVar5,lpPoint);
  SetWindowPos(param_2,(HWND)0x0,local_28.x,local_28.y,0,0,0xd);
  return CONCAT44(local_1c,local_20);
}

