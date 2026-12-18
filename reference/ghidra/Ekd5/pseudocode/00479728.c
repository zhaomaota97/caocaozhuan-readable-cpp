/* Ghidra pseudocode, not original source. Address: 00479728 */

void __cdecl FUN_00479728(uint param_1)

{
  BOOL BVar1;
  
  if (param_1 < 0x200) {
    BVar1 = IsWindowVisible(DAT_004b7508);
    if (BVar1 == 0) {
      FUN_0047467a(&DAT_004b69b0,0,1);
    }
    FUN_00478688(&DAT_004a1b68 + param_1 * 0x48,DAT_004b7508);
    FUN_0047963c(DAT_004b7508);
    ShowWindow(DAT_004b7508,9);
    FUN_0047cae3(0);
  }
  return;
}

