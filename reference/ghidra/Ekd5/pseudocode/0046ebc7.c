/* Ghidra pseudocode, not original source. Address: 0046ebc7 */

undefined4 __thiscall FUN_0046ebc7(void *this,int param_1,undefined4 param_2,undefined4 *param_3)

{
  int iVar1;
  undefined4 uVar2;
  LRESULT LVar3;
  
  iVar1 = (**(code **)(*(int *)((int)this + 0x18) + 0x24))
                    (*(undefined4 *)((int)this + 4),param_1,param_2,param_3);
  if (iVar1 == 0) {
    iVar1 = (**(code **)(*(int *)((int)this + 0x68) + 0x24))
                      (*(undefined4 *)((int)this + 4),param_1,param_2,param_3);
    if (iVar1 == 0) {
      if ((param_1 == 0x4e) && (param_3[2] == -0x227)) {
        LVar3 = SendMessageA((HWND)*param_3,0x130b,0,0);
        FUN_0046edba(this,(char)LVar3);
      }
      uVar2 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
    }
    else {
      uVar2 = 1;
    }
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

