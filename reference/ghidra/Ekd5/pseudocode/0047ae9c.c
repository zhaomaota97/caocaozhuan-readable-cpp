/* Ghidra pseudocode, not original source. Address: 0047ae9c */

undefined4 FUN_0047ae9c(HWND param_1,int param_2,uint param_3,int *param_4)

{
  undefined4 uVar1;
  int iVar2;
  uint uVar3;
  
  if (param_2 == 0x110) {
    DAT_004b7510 = param_4;
    uVar1 = (**(code **)(*param_4 + 0x24))(param_1,0x110,param_3,0x402);
  }
  else if ((DAT_004b7510 == (int *)0x0) ||
          (iVar2 = (**(code **)(*DAT_004b7510 + 0x24))(param_1,param_2,param_3,param_4), iVar2 == 0)
          ) {
    if (param_2 == 2) {
      DAT_004b7510 = (int *)0x0;
    }
    else if (param_2 == 0x111) {
      uVar3 = param_3 & 0xffff;
      if (uVar3 == 2) {
        EndDialog(param_1,0);
      }
      else if (uVar3 == 0x409) {
        FUN_0047ae51(DAT_004b7510,1);
      }
      else if (uVar3 == 0x413) {
        FUN_0047ae51(DAT_004b7510,0);
      }
    }
    uVar1 = 0;
  }
  else {
    uVar1 = 1;
  }
  return uVar1;
}

