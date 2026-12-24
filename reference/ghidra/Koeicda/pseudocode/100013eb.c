/* Ghidra pseudocode, not original source. Address: 100013eb */


/* Library Function - Single Match
    __amsg_exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __amsg_exit(int param_1)

{
  if ((DAT_10008914 == 1) || ((DAT_10008914 == 0 && (DAT_10008918 == 1)))) {
    __FF_MSGBANNER();
  }
  __NMSG_WRITE(param_1);
  (*(code *)PTR___exit_10008034)(0xff);
  return;
}

