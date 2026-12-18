/* Ghidra pseudocode, not original source. Address: 0045ea9f */

void __cdecl FUN_0045ea9f(HWND param_1)

{
  HWND pHVar1;
  undefined1 *puVar2;
  byte *pbVar3;
  int cx;
  int Y;
  int X;
  int cy;
  HWND hWndInsertAfter;
  tagRECT *ptVar4;
  UINT uFlags;
  tagRECT local_13c;
  int local_12c;
  int local_128;
  uint local_124;
  HWND local_120;
  byte *local_11c;
  int local_118 [65];
  uint local_14;
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_00485707;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  ShowWindow(DAT_004b5fe8,0);
  GetClientRect(param_1,&local_13c);
  local_14 = local_13c.bottom - (DAT_0048685c + 4 + DAT_0048686c);
  ptVar4 = &local_13c;
  pHVar1 = GetDlgItem(param_1,0x56c);
  GetClientRect(pHVar1,ptVar4);
  local_14 = local_14 - local_13c.top;
  local_120 = GetDlgItem(param_1,0x56c);
  GetClientRect(local_120,&local_13c);
  local_14 = local_14 - (local_13c.bottom - local_13c.top);
  local_14 = ((int)local_14 < 0) - 1 & local_14;
  local_120 = GetDlgItem(param_1,0x43f);
  FUN_00461b6a(local_120,&local_13c);
  local_128 = (int)(((local_13c.right + local_13c.left) - DAT_00486858) + -2) / 2;
  local_12c = (int)local_14 / 2;
  MoveWindow(local_120,local_128,local_12c,DAT_00486858 + 2,DAT_0048685c + 2,0);
  FUN_0047cae3(7);
  FUN_0047d1ca(7);
  FUN_0047d1f1(0,0x1f,0);
  FUN_004032b0(local_118);
  local_8 = 0;
  FUN_0041fb35(local_118,(uint *)s_U_SELECT_E5_0048bb88);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aab80,0xbb800,0,4);
  FUN_0041fc89(local_118,3,puVar2);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aab80,0xbb800,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486858,DAT_0048685c,pbVar3);
  pHVar1 = SetParent(DAT_004b5fe8,local_120);
  if (pHVar1 == (HWND)0x0) {
    MessageBoxA(param_1,&DAT_0048e4bc,&DAT_0048e4b8,0);
  }
  MoveWindow(DAT_004b5fe8,0,0,DAT_00486858,DAT_0048685c,0);
  local_12c = local_12c + 2 + DAT_0048685c;
  local_120 = GetDlgItem(param_1,0x56c);
  GetClientRect(local_120,&local_13c);
  MoveWindow(local_120,local_128,local_12c,local_13c.right,local_13c.bottom,0);
  local_12c = local_12c + local_13c.bottom;
  local_120 = GetDlgItem(param_1,0x441);
  GetClientRect(local_120,&local_13c);
  MoveWindow(local_120,local_128,local_12c,DAT_00486868 + 2,DAT_0048686c + 2,0);
  FUN_0047cae3(8);
  FUN_0047d1ca(7);
  FUN_0047d1f1(0,0x1f,0);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aab80,0xbb800,0,4);
  FUN_0041fc89(local_118,4,puVar2);
  pbVar3 = (byte *)FUN_0047fa40(&DAT_004aab80,0xbb800,0,4);
  FUN_0047e09b((byte *)0x0,(HGLOBAL)0x0,DAT_00486868,DAT_0048686c,pbVar3);
  FUN_0047d1f1(4,0x1f,0);
  for (local_124 = 0; local_124 < 3; local_124 = local_124 + 1) {
    puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004aab80,local_124 * 0xc80 + 0xbb800,0,4);
    FUN_0041fc89(local_118,local_124,puVar2);
  }
  for (local_124 = 0; local_124 < *(uint *)(DAT_004b5e84 + 0x10c); local_124 = local_124 + 1) {
    if (local_124 < *(uint *)(DAT_004b5e84 + 0x110)) {
      local_11c = (byte *)FUN_0047fa40(&DAT_004aab80,0xbd100,0,4);
    }
    else if (local_124 < (uint)(*(int *)(DAT_004b5e84 + 0x10c) << 1) / 3) {
      local_11c = (byte *)FUN_0047fa40(&DAT_004aab80,0xbc480,0,4);
    }
    else {
      local_11c = (byte *)FUN_0047fa40(&DAT_004aab80,0xbb800,0,4);
    }
    FUN_0047e09b((byte *)((local_124 % 8) * 0x32),(HGLOBAL)((local_124 >> 3) * 0x40 + 0xd),0x32,0x32
                 ,local_11c);
  }
  FUN_004192c5(local_118);
  pHVar1 = SetParent(DAT_004b5fec,local_120);
  if (pHVar1 == (HWND)0x0) {
    MessageBoxA(param_1,&DAT_0048e4c4,&DAT_0048e4c0,0);
  }
  MoveWindow(DAT_004b5fec,0,0,DAT_00486868,DAT_0048686c,0);
  FUN_0047cae3(0);
  ShowWindow(DAT_004b5fe8,5);
  ShowWindow(DAT_004b5fec,5);
  pHVar1 = GetDlgItem(param_1,0x434);
  SetParent(DAT_004b600c,pHVar1);
  ptVar4 = &local_13c;
  pHVar1 = GetDlgItem(param_1,0x434);
  FUN_00461b6a(pHVar1,ptVar4);
  uFlags = 0xc;
  cy = DAT_004868ec + 2;
  cx = DAT_004868e8 + 2;
  Y = ((local_13c.top + -2 + local_13c.bottom) - DAT_004868ec) / 2;
  X = ((local_13c.left + -2 + local_13c.right) - DAT_004868e8) / 2;
  hWndInsertAfter = (HWND)0x0;
  pHVar1 = GetDlgItem(param_1,0x434);
  SetWindowPos(pHVar1,hWndInsertAfter,X,Y,cx,cy,uFlags);
  MoveWindow(DAT_004b600c,0,0,DAT_004868e8,DAT_004868ec,0);
  ShowWindow(DAT_004b600c,5);
  local_8 = 0xffffffff;
  FUN_004032d0(local_118);
  ExceptionList = local_10;
  return;
}

