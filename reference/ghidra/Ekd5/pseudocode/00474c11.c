/* Ghidra pseudocode, not original source. Address: 00474c11 */

bool __cdecl FUN_00474c11(LPCSTR param_1)

{
  int iVar1;
  CHAR local_84 [128];
  
  wvsprintfA(local_84,param_1,&stack0x00000008);
  iVar1 = MessageBoxA(DAT_004b6a68,local_84,&DAT_0048e8ac,0x2035);
  return iVar1 == 4;
}

