/* Ghidra pseudocode, not original source. Address: 100015fe */


/* Library Function - Single Match
    __getptd
   
   Library: Visual Studio 2003 Release */

_ptiddata __cdecl __getptd(void)

{
  DWORD dwErrCode;
  _ptiddata p_Var1;
  int iVar2;
  DWORD DVar3;
  
  dwErrCode = GetLastError();
  p_Var1 = (_ptiddata)(*DAT_10008968)(DAT_10008038);
  if (p_Var1 == (_ptiddata)0x0) {
    p_Var1 = _calloc(1,0x8c);
    if (p_Var1 != (_ptiddata)0x0) {
      iVar2 = (*DAT_1000896c)(DAT_10008038,p_Var1);
      if (iVar2 != 0) {
        p_Var1->_initaddr = &DAT_10008070;
        p_Var1->_holdrand = 1;
        DVar3 = GetCurrentThreadId();
        p_Var1->_thandle = 0xffffffff;
        p_Var1->_tid = DVar3;
        goto LAB_10001663;
      }
    }
    __amsg_exit(0x10);
  }
LAB_10001663:
  SetLastError(dwErrCode);
  return p_Var1;
}

