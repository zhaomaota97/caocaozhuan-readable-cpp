/* Ghidra pseudocode, not original source. Address: 0046dcbb */

void __cdecl FUN_0046dcbb(undefined4 param_1,LPCSTR param_2)

{
  ushort local_84 [64];
  
  _memset(local_84,0,0x40);
  wvsprintfA((LPSTR)local_84,param_2,&stack0x0000000c);
  FUN_0046d43a(local_84);
  return;
}

