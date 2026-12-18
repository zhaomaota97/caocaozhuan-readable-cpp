/* Ghidra pseudocode, not original source. Address: 00461ddc */

void __cdecl FUN_00461ddc(HWND param_1,LPCSTR param_2)

{
  CHAR local_104 [256];
  
  wvsprintfA(local_104,param_2,&stack0x0000000c);
  SetWindowTextA(param_1,local_104);
  return;
}

