/* Ghidra pseudocode, not original source. Address: 0047bb9f */

void FUN_0047bb9f(void)

{
  LONG *pLVar1;
  BOOL BVar2;
  LONG local_34 [4];
  LONG local_24;
  LONG local_20;
  LONG local_1c;
  LONG local_18;
  LONG local_14;
  LONG local_10;
  LONG local_c;
  LONG local_8;
  
  pLVar1 = FUN_0047bac7(local_34);
  local_24 = *pLVar1;
  local_20 = pLVar1[1];
  local_1c = pLVar1[2];
  local_18 = pLVar1[3];
  local_14 = local_24;
  local_10 = local_20;
  local_c = local_1c;
  local_8 = local_18;
  BVar2 = IsIconic(DAT_004b6a68);
  if (BVar2 != 0) {
    ShowWindow(DAT_004b6a68,9);
  }
  SetWindowPos(DAT_004b6a68,(HWND)0x0,0,0,local_c - local_14,(local_8 - local_10) + 1,0x62);
  SendMessageA(DAT_004b6a8c,5,0,local_c - local_14 | (local_8 - local_10) * 0x100);
  SetWindowTextA(DAT_004b6a68,&DAT_0048e848);
  UpdateWindow(DAT_004b6a68);
  return;
}

