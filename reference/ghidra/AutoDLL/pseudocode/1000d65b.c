/* Ghidra pseudocode, not original source. Address: 1000d65b */


FARPROC __fastcall FUN_1000d65b(void *param_1)

{
  FARPROC pFVar1;
  
  if (DAT_10020000 == (FARPROC)0xffffffff) {
    return (FARPROC)0x0;
  }
  pFVar1 = DAT_10020000;
  if (DAT_10020000 == (FARPROC)0x0) {
    pFVar1 = FUN_1000d6db(param_1,0,"AreFileApisANSI",(int *)&DAT_10018830,(int *)"AreFileApisANSI")
    ;
  }
  return pFVar1;
}

