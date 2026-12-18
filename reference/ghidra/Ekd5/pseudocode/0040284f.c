/* Ghidra pseudocode, not original source. Address: 0040284f */

DWORD __fastcall FUN_0040284f(int param_1)

{
  DWORD local_8;
  
  if (*(int *)(param_1 + 4) == 0) {
    local_8 = 0;
  }
  else {
    local_8 = 0x103;
    while (local_8 == 0x103) {
      FUN_0047eac4();
      Sleep(0x32);
      GetExitCodeThread(*(HANDLE *)(param_1 + 4),&local_8);
    }
    *(undefined4 *)(param_1 + 4) = 0;
  }
  return local_8;
}

