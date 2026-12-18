/* Ghidra pseudocode, not original source. Address: 0044a971 */

void __fastcall FUN_0044a971(byte *param_1)

{
  int iVar1;
  DWORD dwStyle;
  HDC hdc;
  undefined1 *puVar2;
  BOOL bMenu;
  tagRECT local_180;
  int local_170;
  tagPOINT local_16c;
  int local_164;
  tagRECT local_160;
  int local_150;
  tagTEXTMETRICA local_14c;
  int local_114 [65];
  void *local_10;
  undefined1 *puStack_c;
  undefined4 local_8;
  
  local_8 = 0xffffffff;
  puStack_c = &LAB_004855fe;
  local_10 = ExceptionList;
  ExceptionList = &local_10;
  FUN_004032b0(local_114);
  local_8 = 0;
  FUN_0047ec2b(&local_164,&local_150);
  local_16c.x = FUN_00455e44(0x4b4250);
  local_16c.y = 0;
  ClientToScreen(DAT_004b6a68,&local_16c);
  local_180.left = 0;
  local_180.top = 0;
  iVar1 = FUN_00455f7c(0x4b4250);
  local_180.right = ((iVar1 + -1) * 6) / 0x30;
  iVar1 = FUN_00455fa3(0x4b4250);
  local_180.bottom = ((iVar1 + -1) * 6) / 0x30;
  bMenu = 0;
  dwStyle = GetWindowLongA(DAT_004b5fd8,-0x10);
  AdjustWindowRect(&local_180,dwStyle,bMenu);
  if (local_164 < ((local_16c.x + local_180.right) - local_180.left) + 1) {
    local_16c.x = (local_180.left - local_180.right) + -1 + local_164;
  }
  param_1[0x508] = 0;
  param_1[0x509] = 0;
  MoveWindow(DAT_004b5fd8,local_16c.x,local_16c.y,(local_180.right - local_180.left) + 1,
             (local_180.bottom - local_180.top) + 1,0);
  GetClientRect(DAT_004b5fd8,&local_160);
  iVar1 = FUN_00455fa3(0x4b4250);
  if ((local_160.bottom - local_160.top) + 1 < (int)(iVar1 + (iVar1 >> 0x1f & 7U)) >> 3) {
    hdc = GetDC(DAT_004b5fd8);
    GetTextMetricsA(hdc,&local_14c);
    ReleaseDC(DAT_004b5fd8,hdc);
    local_170 = local_14c.tmHeight + local_14c.tmExternalLeading;
    MoveWindow(DAT_004b5fd8,local_16c.x,local_16c.y,(local_180.right - local_180.left) + 1,
               (local_180.bottom - local_180.top) + 1 + local_170,0);
  }
  FUN_0041fb35(local_114,(uint *)s_SMLMAP_E5_0048bba8);
  puVar2 = (undefined1 *)FUN_0047fa40(&DAT_004af478,0,0,4);
  FUN_0041fc89(local_114,(uint)*param_1,puVar2);
  FUN_004192c5(local_114);
  local_8 = 0xffffffff;
  FUN_004032d0(local_114);
  ExceptionList = local_10;
  return;
}

