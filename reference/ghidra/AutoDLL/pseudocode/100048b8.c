/* Ghidra pseudocode, not original source. Address: 100048b8 */


/* Library Function - Single Match
    ___vcrt_getptd_noexit
   
   Libraries: Visual Studio 2017 Release, Visual Studio 2019 Release */

LPVOID ___vcrt_getptd_noexit(void)

{
  DWORD dwErrCode;
  LPVOID pvVar1;
  int iVar2;
  LPVOID pvVar3;
  LPVOID pvVar4;
  
  if (DAT_1001e0a0 == 0xffffffff) {
    return (LPVOID)0x0;
  }
  dwErrCode = GetLastError();
  pvVar1 = (LPVOID)___vcrt_FlsGetValue(DAT_1001e0a0);
  if (pvVar1 == (LPVOID)0xffffffff) {
LAB_100048f8:
    pvVar1 = (LPVOID)0x0;
    goto LAB_1000493e;
  }
  if (pvVar1 != (LPVOID)0x0) goto LAB_1000493e;
  iVar2 = ___vcrt_FlsSetValue(DAT_1001e0a0,(LPVOID)0xffffffff);
  if (iVar2 == 0) goto LAB_100048f8;
  pvVar3 = (LPVOID)FUN_10009d80(1,0x28);
  if (pvVar3 == (LPVOID)0x0) {
LAB_10004920:
    ___vcrt_FlsSetValue(DAT_1001e0a0,(LPVOID)0x0);
    pvVar1 = (LPVOID)0x0;
    pvVar4 = pvVar3;
  }
  else {
    iVar2 = ___vcrt_FlsSetValue(DAT_1001e0a0,pvVar3);
    if (iVar2 == 0) goto LAB_10004920;
    pvVar4 = (LPVOID)0x0;
    pvVar1 = pvVar3;
  }
  thunk_FUN_1000a970(pvVar4);
LAB_1000493e:
  SetLastError(dwErrCode);
  return pvVar1;
}

