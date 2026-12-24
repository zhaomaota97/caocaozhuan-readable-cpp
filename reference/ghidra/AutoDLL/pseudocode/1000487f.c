/* Ghidra pseudocode, not original source. Address: 1000487f */


void FUN_1000487f(void)

{
  undefined *puVar1;
  
  if (DAT_1001e0a0 != 0xffffffff) {
    puVar1 = (undefined *)___vcrt_FlsGetValue(DAT_1001e0a0);
    ___vcrt_FlsSetValue(DAT_1001e0a0,(LPVOID)0x0);
    FUN_10004863(puVar1);
  }
  return;
}

