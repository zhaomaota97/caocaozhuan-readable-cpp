/* Ghidra pseudocode, not original source. Address: 100017b6 */


/* Library Function - Single Match
    __freeptd
   
   Library: Visual Studio 2003 Release */

void __cdecl __freeptd(_ptiddata _Ptd)

{
  if (DAT_10008038 != -1) {
    if (_Ptd == (_ptiddata)0x0) {
      _Ptd = (_ptiddata)(*DAT_10008968)(DAT_10008038);
    }
    __freefls_4(_Ptd);
    (*DAT_1000896c)(DAT_10008038,0);
  }
  return;
}

