/* Ghidra pseudocode, not original source. Address: 0040202d */

void FUN_0040202d(void)

{
  int unaff_EBP;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  if (*(int *)(unaff_EBP + 0xc) != 0) {
    FUN_0042c4e0();
    FUN_0040208b(*(void **)(unaff_EBP + -0x24),0,0);
  }
  ExceptionList = *(void **)(unaff_EBP + -0xc);
  return;
}

