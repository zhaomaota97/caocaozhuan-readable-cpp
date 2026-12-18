/* Ghidra pseudocode, not original source. Address: 00465053 */

undefined4 __thiscall FUN_00465053(void *this,uint param_1,undefined4 param_2,int *param_3)

{
  uint uVar1;
  int iVar2;
  undefined4 uVar3;
  int local_8;
  
  local_8 = 0;
  if (param_1 < 0x21) {
    if (param_1 == 0x20) {
      local_8 = (**(code **)(*(int *)this + 0x48))
                          (param_2,(uint)param_3 & 0xffff,(uint)param_3 >> 0x10);
    }
    else if (param_1 == 0x14) {
      local_8 = (**(code **)(*(int *)this + 8))(param_2);
    }
  }
  else if (param_1 < 0x4f) {
    if (param_1 == 0x4e) {
      uVar1 = param_3[2];
      if ((uVar1 == 0xfffffecc) || ((0xfffffecd < uVar1 && (uVar1 < 0xfffffed0)))) {
        return 1;
      }
    }
    else if ((param_1 == 0x2b) && (*param_3 == 100)) {
      local_8 = (**(code **)(*(int *)((int)this + 0x40) + 0x10))(param_3);
    }
  }
  else {
    switch(param_1 - 0x200) {
    case 0:
      local_8 = (**(code **)(*(int *)this + 0x4c))
                          (param_2,CONCAT22((short)(param_1 - 0x200 >> 0x10),param_3._0_2_),
                           (uint)param_3 >> 0x10);
      break;
    case 1:
    case 4:
      iVar2 = FUN_00463ecd((int)this);
      if (iVar2 != 0) {
        SetFocus(*(HWND *)((int)this + 0x10));
      }
      return 0;
    case 2:
    case 5:
      (**(code **)(*(int *)this + 0x50))(param_1,param_2,param_3);
    }
  }
  if (local_8 == 0) {
    uVar3 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  else {
    uVar3 = 1;
  }
  return uVar3;
}

