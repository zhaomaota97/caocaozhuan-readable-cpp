/* Ghidra pseudocode, not original source. Address: 0041923c */

DWORD __thiscall FUN_0041923c(void *this,LPCVOID param_1,DWORD param_2)

{
  BOOL BVar1;
  DWORD local_8;
  
  if ((*(int *)this != 0) &&
     (BVar1 = WriteFile(*(HANDLE *)this,param_1,param_2,&local_8,(LPOVERLAPPED)0x0), BVar1 == 0)) {
    local_8 = 0;
  }
  return local_8;
}

