/* Ghidra pseudocode, not original source. Address: 0046eb1a */

undefined4 __thiscall
FUN_0046eb1a(void *this,undefined4 param_1,undefined4 param_2,undefined4 param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*(int *)((int)this + 0x24) + 0x24))
                    (*(undefined4 *)((int)this + 4),param_1,param_2,param_3);
  if (iVar1 == 0) {
    uVar2 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

