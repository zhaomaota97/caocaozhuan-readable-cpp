/* Ghidra pseudocode, not original source. Address: 004191af */

void __thiscall FUN_004191af(void *this,LONG param_1,int param_2)

{
  undefined4 local_8;
  
  if (param_2 == 0) {
    local_8 = 0;
  }
  else if (param_2 == 1) {
    local_8 = 1;
  }
  else if (param_2 == 2) {
    local_8 = 2;
  }
  else {
    local_8 = 0;
  }
  if (*(int *)this != 0) {
    SetFilePointer(*(HANDLE *)this,param_1,(PLONG)0x0,local_8);
  }
  return;
}

