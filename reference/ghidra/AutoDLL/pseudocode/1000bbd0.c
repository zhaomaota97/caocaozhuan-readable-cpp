/* Ghidra pseudocode, not original source. Address: 1000bbd0 */


/* Library Function - Single Match
    __fileno
   
   Library: Visual Studio */

int __cdecl __fileno(FILE *_File)

{
  __acrt_ptd *p_Var1;
  
  if (_File == (FILE *)0x0) {
    p_Var1 = FUN_1000a95b();
    *(undefined4 *)p_Var1 = 0x16;
    FUN_1000a7dd();
    return -1;
  }
  return _File->_file;
}

