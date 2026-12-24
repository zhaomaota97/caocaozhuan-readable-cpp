/* Ghidra pseudocode, not original source. Address: 100034a6 */


/* Library Function - Single Match
    ___security_init_cookie
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

void __cdecl ___security_init_cookie(void)

{
  if ((DAT_1001e040 == 0xbb40e64e) || ((DAT_1001e040 & 0xffff0000) == 0)) {
    DAT_1001e040 = FUN_10003459();
    if (DAT_1001e040 == 0xbb40e64e) {
      DAT_1001e040 = 0xbb40e64f;
    }
    else if ((DAT_1001e040 & 0xffff0000) == 0) {
      DAT_1001e040 = DAT_1001e040 | (DAT_1001e040 | 0x4711) << 0x10;
    }
  }
  DAT_1001e080 = ~DAT_1001e040;
  return;
}

