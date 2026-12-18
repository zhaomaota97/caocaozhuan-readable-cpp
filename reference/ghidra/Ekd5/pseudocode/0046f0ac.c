/* Ghidra pseudocode, not original source. Address: 0046f0ac */

undefined4 __thiscall FUN_0046f0ac(void *this,int param_1,undefined4 param_2,int *param_3)

{
  int iVar1;
  undefined4 uVar2;
  
  iVar1 = (**(code **)(*(int *)((int)this + 0x14) + 0x24))
                    (*(undefined4 *)((int)this + 4),param_1,param_2,param_3);
  if (iVar1 == 0) {
    if (param_1 == 0x2b) {
      FUN_00471fde(param_3,1,(LONG *)0x0);
    }
    else if (param_1 == 0x405) {
      if ((int)param_3 < 200) {
        FUN_0040d79c(&DAT_004b0770,*(byte *)((int)this + 0xc),*(undefined1 *)((int)this + 0xe),
                     *(undefined1 *)((int)this + 0xf));
      }
      EndDialog(*(HWND *)((int)this + 4),(INT_PTR)param_3);
    }
    uVar2 = (**(code **)(*(int *)this + 4))(param_1,param_2,param_3);
  }
  else {
    uVar2 = 1;
  }
  return uVar2;
}

