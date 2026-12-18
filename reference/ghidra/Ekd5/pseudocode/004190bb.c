/* Ghidra pseudocode, not original source. Address: 004190bb */

undefined4 __thiscall FUN_004190bb(void *this,LPCSTR param_1)

{
  HANDLE pvVar1;
  
  if (*(int *)this == 0) {
    pvVar1 = CreateFileA(param_1,0xc0000000,1,(LPSECURITY_ATTRIBUTES)0x0,4,0x80,(HANDLE)0x0);
    *(HANDLE *)this = pvVar1;
    if (*(int *)this == -1) {
      return 0;
    }
  }
  return 1;
}

