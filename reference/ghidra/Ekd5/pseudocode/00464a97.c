/* Ghidra pseudocode, not original source. Address: 00464a97 */

uint __thiscall FUN_00464a97(void *this,HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  int iVar1;
  HWND pHVar2;
  uint uVar3;
  LRESULT LVar4;
  
  if (param_2 < 0x2c) {
    if (param_2 == 0x2b) {
      if (*(int *)((int)this + 0x10) == param_4[5].unused) {
        FUN_0040b540(&DAT_00492e08,(HDC)param_4[6].unused,1);
        (**(code **)(*(int *)this + 0x2c))(param_4);
        return 1;
      }
      uVar3 = FUN_00471fde(&param_4->unused,1,(LONG *)0x0);
      return uVar3;
    }
    if (param_2 == 2) {
      (**(code **)(*(int *)this + 0x44))();
    }
  }
  else if (param_2 < 0x111) {
    if (param_2 == 0x110) {
      FUN_00472880(this,param_1);
      pHVar2 = GetDlgItem(param_1,(int)param_4);
      FUN_004728a0(this,pHVar2);
      FUN_00464a44((int)this);
      SendMessageA(*(HWND *)((int)this + 0x10),0x1001,0,0x1000013);
      FUN_0046280a(this,*(undefined4 *)((int)this + 0x10));
      (**(code **)(*(int *)this + 0x28))();
      FUN_004639d7((int)this + 0x40);
      return (uint)(param_3 == *(HDC *)((int)this + 0x10));
    }
    if ((param_2 == 0x4e) && (param_4->unused == *(int *)((int)this + 0x10))) {
      iVar1 = param_4[2].unused;
      if (iVar1 == -0x6c) {
        (**(code **)(*(int *)this + 0x3c))(param_4[4].unused);
      }
      else if (iVar1 == -0x65) {
        LVar4 = SendMessageA((HWND)param_4->unused,0x102c,param_4[3].unused,1);
        if (LVar4 == 1) {
          (**(code **)(*(int *)this + 0x30))(param_4[3].unused);
        }
      }
      else if (iVar1 == -8) {
        (**(code **)(*(int *)this + 0x40))();
      }
      return 1;
    }
  }
  else if (param_2 < 0x310) {
    if (param_2 == 0x30f) {
      FUN_0047252b(*(HWND *)((int)this + 0xc));
    }
    else if (param_2 == 0x135) {
      FUN_00471981(param_3,param_4,1,(undefined4 *)0x0,(LONG *)0x0);
    }
    else if (param_2 == 0x136) {
      FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
    }
    else if (param_2 == 0x138) {
      FUN_0047158b(param_3,param_4,1,(LONG *)0x0);
    }
  }
  else if (param_2 == 0x311) {
    FUN_0047257e(*(HWND *)((int)this + 0xc));
  }
  return 0;
}

