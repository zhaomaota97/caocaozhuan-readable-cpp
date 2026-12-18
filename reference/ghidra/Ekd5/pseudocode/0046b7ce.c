/* Ghidra pseudocode, not original source. Address: 0046b7ce */

undefined4 __thiscall
FUN_0046b7ce(void *this,undefined4 param_1,int param_2,uint param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int iVar2;
  LRESULT LVar3;
  
  if (param_2 == 0x110) {
    FUN_0046b931(this);
    (**(code **)(*(int *)((int)this + 0xc) + 0x24))(param_1,0x110,param_3,0x5b1);
    (**(code **)(*(int *)((int)this + 0x6a0) + 0x24))(param_1,0x110,param_3,0x3eb);
    FUN_00472a30((void *)((int)this + 0xc),(int)this + 0x6a0);
    FUN_0046b9dc(this,'\0');
    uVar1 = 0;
  }
  else {
    iVar2 = (**(code **)(*(int *)((int)this + 0xc) + 0x24))(param_1,param_2,param_3,param_4);
    if (iVar2 == 0) {
      iVar2 = (**(code **)(*(int *)((int)this + 0x6a0) + 0x24))(param_1,param_2,param_3,param_4);
      if (iVar2 == 0) {
        if (param_2 == 0x4e) {
          if (param_4[2] == -0x227) {
            LVar3 = SendMessageA((HWND)*param_4,0x130b,0,0);
            FUN_0046b9dc(this,(char)LVar3);
          }
        }
        else if ((param_2 == 0x111) && ((param_3 & 0xffff) == 2)) {
          EndDialog(*(HWND *)this,0);
        }
        uVar1 = 0;
      }
      else {
        uVar1 = 1;
      }
    }
    else {
      uVar1 = 1;
    }
  }
  return uVar1;
}

