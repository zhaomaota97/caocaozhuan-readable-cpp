/* Ghidra pseudocode, not original source. Address: 00485740 */

void Unwind_00485740(void)

{
  int unaff_EBP;
  
  if (*(int *)(unaff_EBP + -0x10) == 0) {
    *(undefined4 *)(unaff_EBP + -0x14) = 0;
  }
  else {
    *(int *)(unaff_EBP + -0x14) = *(int *)(unaff_EBP + -0x10) + 0x24;
  }
  FUN_0042b510();
  return;
}

