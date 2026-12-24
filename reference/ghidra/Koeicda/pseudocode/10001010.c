/* Ghidra pseudocode, not original source. Address: 10001010 */


undefined4 __cdecl FUN_10001010(LPCSTR param_1,LPSTR param_2)

{
  BOOL BVar1;
  _PROCESS_INFORMATION local_54;
  _STARTUPINFOA local_44;
  
  GetStartupInfoA(&local_44);
  local_44.wShowWindow = 0;
  BVar1 = CreateProcessA(param_1,param_2,(LPSECURITY_ATTRIBUTES)0x0,(LPSECURITY_ATTRIBUTES)0x0,0,0,
                         (LPVOID)0x0,(LPCSTR)0x0,&local_44,&local_54);
  if (BVar1 == 0) {
    return 0;
  }
  WaitForInputIdle(local_54.hProcess,0xffffffff);
  CloseHandle(local_54.hThread);
  BVar1 = CloseHandle(local_54.hProcess);
  return CONCAT31((int3)((uint)BVar1 >> 8),1);
}

