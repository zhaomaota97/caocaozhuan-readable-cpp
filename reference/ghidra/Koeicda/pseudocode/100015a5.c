/* Ghidra pseudocode, not original source. Address: 100015a5 */


/* Library Function - Single Match
    __exit
   
   Library: Visual Studio 2003 Release */

void __cdecl __exit(int _Code)

{
  doexit(_Code,1,0);
  return;
}

