/* Ghidra pseudocode, not original source. Address: 004193a5 */

DWORD __fastcall FUN_004193a5(int *param_1)

{
  undefined4 local_8;
  
  local_8 = 0;
  if (*param_1 != 0) {
    local_8 = GetFileSize((HANDLE)*param_1,(LPDWORD)0x0);
    if (local_8 == 0xffffffff) {
      local_8 = 0;
    }
  }
  return local_8;
}

