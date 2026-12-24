/* Ghidra pseudocode, not original source. Address: 10002f87 */


/* Library Function - Single Match
    ___initmbctable
   
   Library: Visual Studio 2003 Release */

undefined4 ___initmbctable(void)

{
  if (DAT_1000912c == 0) {
    __setmbcp(-3);
    DAT_1000912c = 1;
  }
  return 0;
}

