/* Ghidra pseudocode, not original source. Address: 00448394 */

void __thiscall FUN_00448394(void *this,int param_1,undefined1 param_2,int param_3)

{
  int iVar1;
  int iVar2;
  
  iVar1 = (int)this + (uint)(param_1 != 0) * 0x2c + 4;
  iVar2 = (int)this + (uint)(param_1 == 0) * 0x2c + 4;
  FUN_00445c81(iVar1);
  switch(param_2) {
  case 0:
    FUN_0044620b(this,iVar1,iVar2,param_3,0);
    break;
  case 1:
    FUN_0044620b(this,iVar1,iVar2,param_3,1);
    break;
  case 2:
    FUN_00446613(this,iVar1,iVar2,param_3);
    break;
  case 3:
    FUN_004469eb(this,iVar1,iVar2,param_3);
    break;
  case 4:
    FUN_00446db6(this,iVar1,iVar2,param_3);
  }
  return;
}

