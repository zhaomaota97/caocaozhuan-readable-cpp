/* Ghidra pseudocode, not original source. Address: 10001f10 */


undefined4 FUN_10001f10(HMODULE param_1,int param_2)

{
  HANDLE hObject;
  
  if (param_2 == 1) {
    DAT_1001e998 = param_1;
    DisableThreadLibraryCalls(param_1);
    InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9b4);
    InitializeCriticalSection((LPCRITICAL_SECTION)&DAT_1001e9cc);
    hObject = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,FUN_10001230,(LPVOID)0x0,0,(LPDWORD)0x0);
    if (hObject != (HANDLE)0x0) {
      CloseHandle(hObject);
    }
  }
  return 1;
}

