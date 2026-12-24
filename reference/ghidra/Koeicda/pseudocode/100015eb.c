/* Ghidra pseudocode, not original source. Address: 100015eb */


/* Library Function - Single Match
    __initptd
   
   Library: Visual Studio 2003 Release */

void __cdecl __initptd(_ptiddata _Ptd,pthreadlocinfo _Locale)

{
  _Ptd->_initaddr = &DAT_10008070;
  _Ptd->_holdrand = 1;
  return;
}

