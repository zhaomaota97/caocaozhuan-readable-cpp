/* Ghidra pseudocode, not original source. Address: 10002885 */


/* Library Function - Single Match
    ___onexitinit
   
   Library: Visual Studio 2003 Release */

undefined4 ___onexitinit(void)

{
  DAT_10009128 = _malloc(0x80);
  if (DAT_10009128 == (undefined4 *)0x0) {
    return 0x18;
  }
  *DAT_10009128 = 0;
  DAT_10009124 = DAT_10009128;
  return 0;
}

