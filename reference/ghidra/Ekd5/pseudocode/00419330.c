/* Ghidra pseudocode, not original source. Address: 00419330 */

DWORD FUN_00419330(LPCSTR param_1)

{
  HANDLE hFindFile;
  _WIN32_FIND_DATAA local_148;
  DWORD local_8;
  
  local_8 = 0;
  hFindFile = FindFirstFileA(param_1,&local_148);
  if (hFindFile != (HANDLE)0xffffffff) {
    if (local_148.nFileSizeHigh != 0) {
      return 0;
    }
    local_8 = local_148.nFileSizeLow;
  }
  if (hFindFile != (HANDLE)0x0) {
    FindClose(hFindFile);
  }
  return local_8;
}

