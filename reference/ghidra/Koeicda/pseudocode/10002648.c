/* Ghidra pseudocode, not original source. Address: 10002648 */


/* Library Function - Single Match
    __FF_MSGBANNER
   
   Library: Visual Studio 2003 Release */

void __cdecl __FF_MSGBANNER(void)

{
  if ((DAT_10008914 == 1) || ((DAT_10008914 == 0 && (DAT_10008918 == 1)))) {
    __NMSG_WRITE(0xfc);
    if (DAT_10008a84 != (code *)0x0) {
      (*DAT_10008a84)();
    }
    __NMSG_WRITE(0xff);
  }
  return;
}

