/* Ghidra pseudocode, not original source. Address: 1000d973 */


bool __fastcall FUN_1000d973(void *param_1)

{
  FARPROC pFVar1;
  bool bVar2;
  
  if (DAT_1002000c == -1) {
    pFVar1 = (FARPROC)0x0;
  }
  else {
    bVar2 = DAT_1002000c == 0;
    if (!bVar2) goto LAB_1000d9a0;
    pFVar1 = FUN_1000d6db(param_1,3,"FlsGetValue2",(int *)&DAT_10018844,(int *)"FlsGetValue2");
  }
  bVar2 = pFVar1 == (FARPROC)0x0;
LAB_1000d9a0:
  return !bVar2;
}

