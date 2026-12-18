/* Ghidra pseudocode, not original source. Address: 0047bc88 */

void __cdecl FUN_0047bc88(int param_1)

{
  BOOL BVar1;
  uint local_c;
  
  local_c = GetWindowLongA(DAT_004b6a68,-0x10);
  if (param_1 == 0) {
    local_c = local_c & 0xfffcffff;
  }
  else {
    local_c = local_c | 0x30000;
  }
  SetWindowLongA(DAT_004b6a68,-0x10,local_c);
  BVar1 = IsIconic(DAT_004b6a68);
  if (BVar1 == 0) {
    GetWindowRect(DAT_004b6a68,(LPRECT)&DAT_004b7548);
  }
  SetWindowTextA(DAT_004b6a68,&DAT_0048e848);
  UpdateWindow(DAT_004b6a68);
  return;
}

