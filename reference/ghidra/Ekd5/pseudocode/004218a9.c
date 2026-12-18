/* Ghidra pseudocode, not original source. Address: 004218a9 */

void __thiscall FUN_004218a9(void *this,int param_1,int param_2,undefined1 param_3)

{
  undefined4 in_EAX;
  int iVar1;
  
  iVar1 = FUN_004217ff(this,CONCAT31((int3)((uint)in_EAX >> 8),param_3));
  if (iVar1 != 0) {
    FUN_00421879(param_1,param_2);
  }
  return;
}

