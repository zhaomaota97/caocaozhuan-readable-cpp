/* Ghidra pseudocode, not original source. Address: 0041fb86 */

bool __thiscall FUN_0041fb86(void *this,uint *param_1)

{
  int iVar1;
  
  iVar1 = FUN_00418f5c(this,param_1,0);
  if (iVar1 != 0) {
    FUN_00419184(this,0x10,(LPVOID)((int)this + 4),0x100);
  }
  else {
    FUN_0042f699(0);
  }
  return iVar1 != 0;
}

