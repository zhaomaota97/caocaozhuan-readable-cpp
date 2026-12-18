/* Ghidra pseudocode, not original source. Address: 0047c2aa */

void __thiscall FUN_0047c2aa(void *this,LPTHREAD_START_ROUTINE param_1,int param_2)

{
  HANDLE pvVar1;
  
  pvVar1 = CreateThread((LPSECURITY_ATTRIBUTES)0x0,0,param_1,(LPVOID)0x0,4,(LPDWORD)((int)this + 4))
  ;
  *(HANDLE *)this = pvVar1;
  if (*(int *)this == 0) {
    FUN_0042b5f0(1);
  }
  else {
    FUN_0047c2ff(this,param_2);
    *(undefined4 *)((int)this + 8) = 0;
  }
  return;
}

