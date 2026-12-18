/* Ghidra pseudocode, not original source. Address: 0044847b */

void __thiscall FUN_0044847b(void *this,int param_1,char param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)this + (uint)(param_1 != 0) * 0x2c + 4;
  iVar2 = (int)this + (uint)(param_1 == 0) * 0x2c + 4;
  if (param_2 == '\0') {
    FUN_00445c81(iVar1);
    FUN_0044711f(this,iVar1,iVar2,param_3);
  }
  else if (param_2 == '\x01') {
    FUN_00445c81(iVar1);
    FUN_004475be(this,iVar1,iVar2,param_3);
  }
  else if (param_2 == '\x02') {
    FUN_00448004(this,iVar1,iVar2);
  }
  return;
}

