/* Ghidra pseudocode, not original source. Address: 00449d96 */

void FUN_00449d96(void)

{
  bool bVar1;
  undefined3 extraout_var;
  BOOL BVar2;
  
  bVar1 = FUN_0040b922();
  if (CONCAT31(extraout_var,bVar1) != 0) {
    BVar2 = IsWindowVisible(DAT_004b5fd8);
    if (BVar2 == 0) {
      FUN_0044a88a(0x4b3d08);
      ShowWindow(DAT_004b5fd8,5);
      FUN_0044a88a(0x4b3d08);
    }
    else {
      BringWindowToTop(DAT_004b5fd8);
    }
  }
  return;
}

