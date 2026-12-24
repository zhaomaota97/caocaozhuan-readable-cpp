/* Ghidra pseudocode, not original source. Address: 1000a1af */


__acrt_ptd * FUN_1000a1af(void)

{
  DWORD dwErrCode;
  int iVar1;
  __acrt_ptd *p_Var2;
  
  dwErrCode = GetLastError();
  iVar1 = FUN_1000d8aa();
  if (iVar1 == 0) {
    SetLastError(dwErrCode);
    return (__acrt_ptd *)0x0;
  }
  p_Var2 = FUN_1000c020(1,0x364);
  if (p_Var2 == (__acrt_ptd *)0x0) {
    FUN_1000d8aa();
    FUN_1000a970((LPVOID)0x0);
    SetLastError(dwErrCode);
    p_Var2 = (__acrt_ptd *)0x0;
  }
  else {
    iVar1 = FUN_1000d8aa();
    if (iVar1 == 0) {
      FUN_1000d8aa();
      FUN_1000a970(p_Var2);
      p_Var2 = (__acrt_ptd *)0x0;
    }
    else {
      construct_ptd(p_Var2,(__crt_locale_data **)&DAT_1001f430);
      FUN_1000a970((LPVOID)0x0);
    }
    SetLastError(dwErrCode);
  }
  return p_Var2;
}

