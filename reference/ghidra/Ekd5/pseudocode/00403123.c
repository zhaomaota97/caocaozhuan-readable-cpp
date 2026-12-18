/* Ghidra pseudocode, not original source. Address: 00403123 */

void FUN_00403123(void)

{
  int unaff_EBP;
  
  *(undefined4 *)(unaff_EBP + -4) = 0xffffffff;
  FUN_004025ae(*(void **)(unaff_EBP + -0x18),1);
  ExceptionList = *(void **)(unaff_EBP + -0xc);
  return;
}

