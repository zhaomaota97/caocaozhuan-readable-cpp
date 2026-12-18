/* Ghidra pseudocode, not original source. Address: 00419102 */

DWORD __thiscall FUN_00419102(void *this,LPVOID param_1,DWORD param_2)

{
  BOOL BVar1;
  int local_10;
  DWORD local_8;
  
  if (*(int *)this == 0) {
    local_8 = 0;
  }
  else {
    local_10 = 0;
    while (BVar1 = ReadFile(*(HANDLE *)this,param_1,param_2,&local_8,(LPOVERLAPPED)0x0), BVar1 == 0)
    {
      if (5 < local_10) {
        return 0;
      }
      local_10 = local_10 + 1;
    }
  }
  return local_8;
}

