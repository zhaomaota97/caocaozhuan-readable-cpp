/* Ghidra pseudocode, not original source. Address: 00474bd7 */

void __cdecl FUN_00474bd7(LPCSTR param_1)

{
  CHAR local_84 [128];
  
  wvsprintfA(local_84,param_1,&stack0x00000008);
  MessageBoxA(DAT_004b6a68,local_84,&DAT_0048e894,0x2030);
  return;
}

