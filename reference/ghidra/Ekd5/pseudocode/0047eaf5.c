/* Ghidra pseudocode, not original source. Address: 0047eaf5 */

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void __cdecl FUN_0047eaf5(int param_1)

{
  bool bVar1;
  BOOL BVar2;
  undefined3 extraout_var;
  tagMSG local_24;
  uint local_8;
  
  if (param_1 == 1) {
    while (bVar1 = FUN_0047ea6a(), CONCAT31(extraout_var,bVar1) != 0) {
      FUN_0047ea7b(&local_8,&param_1);
    }
  }
  else if (param_1 == 2) {
    while (BVar2 = PeekMessageA(&local_24,(HWND)0x0,0,0,1), BVar2 != 0) {
      if (local_24.message == 0x201) {
        _DAT_004ba3b8 = _DAT_004ba3b8 | 1;
LAB_0047eb57:
        local_24.message = 0;
      }
      else {
        if (local_24.message == 0x202) {
          _DAT_004ba3b8 = _DAT_004ba3b8 & 0xfffffffe;
          goto LAB_0047eb57;
        }
        if (local_24.message == 0x204) {
          _DAT_004ba3b8 = _DAT_004ba3b8 | 2;
          goto LAB_0047eb57;
        }
        if (local_24.message == 0x205) {
          _DAT_004ba3b8 = _DAT_004ba3b8 & 0xfffffffd;
          goto LAB_0047eb57;
        }
      }
      TranslateMessage(&local_24);
      DispatchMessageA(&local_24);
    }
  }
  return;
}

