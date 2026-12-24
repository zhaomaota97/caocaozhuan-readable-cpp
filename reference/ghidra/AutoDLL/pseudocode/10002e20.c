/* Ghidra pseudocode, not original source. Address: 10002e20 */


undefined4 __cdecl FUN_10002e20(int *param_1,uint param_2,byte param_3)

{
  uint uVar1;
  int *lpBaseAddress;
  HANDLE hProcess;
  LPCVOID pvVar2;
  byte *lpBuffer;
  SIZE_T nSize;
  int **lpNumberOfBytesWritten;
  
  lpBaseAddress = param_1;
  if (((param_1 != (int *)0x0) && ((char)param_1[1] != '\0')) && (param_2 < 0x35)) {
    pvVar2 = (LPCVOID)(*param_1 + param_2 * 0x1b + 0xabfa1);
    uVar1 = FUN_10002a90(pvVar2,(LPCVOID)0x1);
    lpBaseAddress = (int *)(-(uint)((uVar1 & 0xff) != 0) & (uint)pvVar2);
    if ((lpBaseAddress != (int *)0x0) && (param_3 < 0x20)) {
      lpNumberOfBytesWritten = &param_1;
      param_1 = (int *)0x0;
      nSize = 1;
      lpBuffer = &param_3;
      hProcess = GetCurrentProcess();
      lpBaseAddress =
           (int *)WriteProcessMemory(hProcess,lpBaseAddress,lpBuffer,nSize,
                                     (SIZE_T *)lpNumberOfBytesWritten);
      if ((lpBaseAddress != (int *)0x0) && (param_1 == (int *)0x1)) {
        return CONCAT31((int3)((uint)lpBaseAddress >> 8),1);
      }
    }
  }
  return (uint)lpBaseAddress & 0xffffff00;
}

