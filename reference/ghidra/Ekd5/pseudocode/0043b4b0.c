/* Ghidra pseudocode, not original source. Address: 0043b4b0 */

bool __thiscall FUN_0043b4b0(void *this,int param_1,char param_2,byte param_3)

{
  bool bVar1;
  uint uVar2;
  
  if (param_2 == '\x01') {
    uVar2 = FUN_0043b50d(this,0,param_1);
    bVar1 = FUN_0047fb32(uVar2);
  }
  else {
    uVar2 = FUN_0043b73f(this,0,param_1,param_3);
    bVar1 = FUN_0047fb32(uVar2);
  }
  return bVar1;
}

