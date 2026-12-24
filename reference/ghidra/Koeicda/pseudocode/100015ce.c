/* Ghidra pseudocode, not original source. Address: 100015ce */


/* Library Function - Single Match
    __mtterm
   
   Library: Visual Studio 2003 Release */

void __cdecl __mtterm(void)

{
  if (DAT_10008038 != -1) {
    (*DAT_10008970)(DAT_10008038);
    DAT_10008038 = -1;
  }
  __mtdeletelocks();
  return;
}

