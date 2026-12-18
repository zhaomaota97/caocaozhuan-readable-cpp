/* Ghidra pseudocode, not original source. Address: 004680e7 */

undefined4 __thiscall
FUN_004680e7(void *this,undefined4 param_1,int param_2,uint param_3,undefined4 *param_4)

{
  undefined4 uVar1;
  int iVar2;
  LRESULT LVar3;
  
  if (param_2 == 0x110) {
    (**(code **)(*(int *)this + 0x28))();
    (**(code **)(*(int *)((int)this + 0x5c) + 0x24))(param_1,0x110,param_3,0x5b1);
    (**(code **)(*(int *)((int)this + 0xdb4) + 0x24))(param_1,0x110,param_3,0x3eb);
    FUN_004682d6(this,'\0');
    uVar1 = 0;
  }
  else {
    iVar2 = (**(code **)(*(int *)((int)this + 0x5c) + 0x24))(param_1,param_2,param_3,param_4);
    if (iVar2 == 0) {
      iVar2 = (**(code **)(*(int *)((int)this + 0xdb4) + 0x24))(param_1,param_2,param_3,param_4);
      if (iVar2 == 0) {
        if (param_2 == 0x4e) {
          if (param_4[2] == -0x227) {
            LVar3 = SendMessageA((HWND)*param_4,0x130b,0,0);
            FUN_004682d6(this,(char)LVar3);
          }
        }
        else if ((param_2 == 0x111) && ((param_3 & 0xffff) == 2)) {
          EndDialog(*(HWND *)((int)this + 0x50),0);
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

