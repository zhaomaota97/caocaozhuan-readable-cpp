/* Ghidra pseudocode, not original source. Address: 0046aa02 */

uint __thiscall FUN_0046aa02(void *this,HWND param_1,uint param_2,uint param_3,HWND param_4)

{
  byte bVar1;
  bool bVar2;
  uint uVar3;
  int iVar4;
  HWND pHVar5;
  undefined3 extraout_var;
  LRESULT LVar6;
  undefined2 extraout_var_00;
  
  if (param_2 == 0x110) {
    FUN_0046aeb8(this);
    (**(code **)(*(int *)((int)this + 0xe0) + 0x24))(param_1,0x110,param_3,0x3eb);
    (**(code **)(*(int *)((int)this + 0xc) + 0x24))(param_1,0x110,param_3,0x5b1);
    FUN_0044f960((void *)((int)this + 0x1b0),*(undefined4 *)this);
    FUN_00469c60((void *)((int)this + 0x1b0));
    FUN_0046af6e(this,'\0');
    uVar3 = 0;
  }
  else {
    iVar4 = (**(code **)(*(int *)((int)this + 0xc) + 0x24))(param_1,param_2,param_3,param_4);
    if (iVar4 == 0) {
      iVar4 = (**(code **)(*(int *)((int)this + 0xe0) + 0x24))(param_1,param_2,param_3,param_4);
      if (iVar4 == 0) {
        if (param_2 < 0x21) {
          if (param_2 == 0x20) {
            uVar3 = FUN_0046a7e8((void *)((int)this + 0x1b0),param_3,
                                 CONCAT22(extraout_var_00,param_4._0_2_));
            return uVar3;
          }
          if (param_2 == 2) {
            FUN_00469e77();
            FUN_0044f960((void *)((int)this + 0x1b0),0);
          }
        }
        else if (param_2 < 0x4f) {
          if (param_2 == 0x4e) {
            if (param_4[2].unused == -0x227) {
              LVar6 = SendMessageA((HWND)param_4->unused,0x130b,0,0);
              FUN_0046af6e(this,(char)LVar6);
            }
          }
          else {
            if (param_2 == 0x2b) {
              uVar3 = FUN_0046a1a3((void *)((int)this + 0x1b0),(int)param_4);
              return uVar3;
            }
            if (param_2 == 0x2c) {
              bVar2 = FUN_0046a118((void *)((int)this + 0x1b0),param_3,(int)param_4);
              return CONCAT31(extraout_var,bVar2);
            }
          }
        }
        else {
          switch(param_2) {
          case 0x111:
            uVar3 = param_3 & 0xffff;
            if (uVar3 < 0x404) {
              if (uVar3 == 0x403) {
                FUN_00469adc((void *)((int)this + 0x1b0),-1);
              }
              else if (uVar3 == 2) {
                EndDialog(*(HWND *)this,0);
              }
            }
            else if (uVar3 == 0x404) {
              FUN_00469adc((void *)((int)this + 0x1b0),1);
            }
            else if (uVar3 == 0x44a) {
              FUN_00469ecb((void *)((int)this + 0x1b0),(short)(param_3 >> 0x10),param_4);
            }
            break;
          case 0x138:
            (*(code *)**(undefined4 **)((int)this + 0x1b0))(param_3,param_4);
            break;
          case 0x200:
            uVar3 = FUN_0046a852((int *)((int)this + 0x1b0));
            return uVar3;
          case 0x202:
            pHVar5 = GetCapture();
            if (pHVar5 == param_1) {
              FUN_0046a72e((int)this + 0x1b0);
              bVar1 = FUN_00469b7e((int)this + 0x1b0);
              (**(code **)(*(int *)((int)this + 0x1b0) + 8))(bVar1);
              FUN_0046a75c((int)this + 0x1b0);
            }
            break;
          case 0x205:
            pHVar5 = GetCapture();
            if (pHVar5 == param_1) {
              FUN_0046a72e((int)this + 0x1b0);
              bVar1 = FUN_00469b7e((int)this + 0x1b0);
              (**(code **)(*(int *)((int)this + 0x1b0) + 0xc))(bVar1);
              FUN_0046a75c((int)this + 0x1b0);
            }
          }
        }
        uVar3 = 0;
      }
      else {
        uVar3 = 1;
      }
    }
    else {
      uVar3 = 1;
    }
  }
  return uVar3;
}

