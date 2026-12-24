/* Ghidra pseudocode, not original source. Address: 1000d685 */


FARPROC __fastcall FUN_1000d685(void *param_1)

{
  FARPROC pFVar1;
  
  if (DAT_10020048 == (FARPROC)0xffffffff) {
    return (FARPROC)0x0;
  }
  pFVar1 = DAT_10020048;
  if (DAT_10020048 == (FARPROC)0x0) {
    pFVar1 = FUN_1000d6db(param_1,0x12,"LCMapStringEx",(int *)&DAT_1001885c,(int *)"LCMapStringEx");
  }
  return pFVar1;
}

