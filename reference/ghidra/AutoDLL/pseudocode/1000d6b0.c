/* Ghidra pseudocode, not original source. Address: 1000d6b0 */


FARPROC __fastcall FUN_1000d6b0(void *param_1)

{
  FARPROC pFVar1;
  
  if (DAT_10020050 == (FARPROC)0xffffffff) {
    return (FARPROC)0x0;
  }
  pFVar1 = DAT_10020050;
  if (DAT_10020050 == (FARPROC)0x0) {
    pFVar1 = FUN_1000d6db(param_1,0x14,"LocaleNameToLCID",(int *)&DAT_10018874,
                          (int *)"LocaleNameToLCID");
  }
  return pFVar1;
}

