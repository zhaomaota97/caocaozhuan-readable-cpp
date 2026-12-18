/* Ghidra pseudocode, not original source. Address: 0047c0e9 */

void FUN_0047c0e9(void)

{
  BOOL BVar1;
  
  BVar1 = IsWindowVisible(DAT_004b5fdc);
  if (BVar1 != 0) {
    ShowWindow(DAT_004b5fdc,0);
  }
  BVar1 = IsWindowVisible(DAT_004b5fd8);
  if (BVar1 != 0) {
    SendMessageA(DAT_004b5fd8,0x111,0x9cbd,0);
  }
  BVar1 = IsWindowVisible(DAT_004b7508);
  if (BVar1 != 0) {
    ShowWindow(DAT_004b7508,0);
  }
  return;
}

