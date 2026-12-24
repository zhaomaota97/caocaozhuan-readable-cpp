/* Ghidra pseudocode, not original source. Address: 100054b2 */


void Catch_All_100054b2(void)

{
  int iVar1;
  int unaff_EBP;
  
  iVar1 = ___vcrt_getptd();
  *(undefined4 *)(iVar1 + 0x1c) = *(undefined4 *)(unaff_EBP + 8);
  FUN_100047f6((int *)0x0,(byte *)0x0);
                    /* WARNING: Subroutine does not return */
  _abort();
}

