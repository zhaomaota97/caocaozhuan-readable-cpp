/* Ghidra pseudocode, not original source. Address: 004814b8 */

void FUN_004814b8(void)

{
  undefined4 unaff_EBX;
  int unaff_EBP;
  int unaff_ESI;
  undefined4 unaff_EDI;
  
  if (*(int *)(unaff_EBP + -0x20) == 0) {
    FUN_00481590(unaff_EDI,unaff_EBX,unaff_ESI,*(undefined **)(unaff_EBP + 0x18));
  }
  return;
}

