/* Ghidra pseudocode, not original source. Address: 0047c2ff */

void __thiscall FUN_0047c2ff(void *this,int param_1)

{
  BOOL BVar1;
  
  BVar1 = SetThreadPriority(*(HANDLE *)this,param_1);
  if (BVar1 == 0) {
    FUN_0042b5f0(1);
  }
  return;
}

