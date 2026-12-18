/* Ghidra pseudocode, not original source. Address: 0046c065 */

undefined4 __thiscall FUN_0046c065(void *this,HWND param_1,uint param_2,uint param_3,HWND param_4)

{
  byte bVar1;
  undefined4 in_EAX;
  undefined2 uVar6;
  int iVar2;
  undefined4 uVar3;
  HWND pHVar4;
  uint uVar5;
  
  uVar6 = (undefined2)((uint)in_EAX >> 0x10);
  if (param_2 == 0x110) {
    (**(code **)(*(int *)((int)this + 8) + 0x24))(param_1,0x110,param_3,0x5b1);
    FUN_0046c43a(this);
    return 0;
  }
  if (param_2 != 0x138) {
    iVar2 = (**(code **)(*(int *)((int)this + 8) + 0x24))(param_1,param_2,param_3,param_4);
    uVar6 = 0;
    if (iVar2 != 0) {
      return 1;
    }
  }
  if (param_2 < 0x21) {
    if (param_2 == 0x20) {
      uVar3 = FUN_0046a7e8((void *)((int)this + 0x6a0),param_3,CONCAT22(uVar6,param_4._0_2_));
      return uVar3;
    }
    if (param_2 == 2) {
      FUN_00469e77();
      FUN_0044f960((void *)((int)this + 0x6a0),0);
    }
  }
  else if (param_2 < 0x112) {
    if (param_2 == 0x111) {
      uVar5 = param_3 & 0xffff;
      if (uVar5 < 0x404) {
        if (uVar5 == 0x403) {
          FUN_00469adc((void *)((int)this + 0x6a0),-1);
        }
        else if (uVar5 == 2) {
          EndDialog(*(HWND *)this,0);
        }
      }
      else if (uVar5 == 0x404) {
        FUN_00469adc((void *)((int)this + 0x6a0),1);
      }
      else if (uVar5 == 0x44a) {
        FUN_00469ecb((void *)((int)this + 0x6a0),(short)(param_3 >> 0x10),param_4);
      }
    }
    else {
      if (param_2 == 0x2b) {
        uVar3 = FUN_0046a1a3((void *)((int)this + 0x6a0),(int)param_4);
        return uVar3;
      }
      if (param_2 == 0x2c) {
        FUN_0046a118((void *)((int)this + 0x6a0),param_3,(int)param_4);
        return 1;
      }
    }
  }
  else {
    switch(param_2) {
    case 0x138:
      (*(code *)**(undefined4 **)((int)this + 0x6a0))(param_3,param_4);
      break;
    case 0x200:
      uVar3 = FUN_0046a852((int *)((int)this + 0x6a0));
      return uVar3;
    case 0x202:
      pHVar4 = GetCapture();
      if (pHVar4 == param_1) {
        FUN_0046a72e((int)this + 0x6a0);
        bVar1 = FUN_00469b7e((int)this + 0x6a0);
        (**(code **)(*(int *)((int)this + 0x6a0) + 8))(bVar1);
        FUN_0046a75c((int)this + 0x6a0);
      }
      break;
    case 0x205:
      pHVar4 = GetCapture();
      if (pHVar4 == param_1) {
        FUN_0046a72e((int)this + 0x6a0);
        bVar1 = FUN_00469b7e((int)this + 0x6a0);
        (**(code **)(*(int *)((int)this + 0x6a0) + 0xc))(bVar1);
        FUN_0046a75c((int)this + 0x6a0);
      }
    }
  }
  return 0;
}

