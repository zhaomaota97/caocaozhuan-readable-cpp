/* Ghidra pseudocode, not original source. Address: 00477794 */

undefined4 FUN_00477794(HWND param_1,uint param_2,HDC param_3,HWND param_4)

{
  bool bVar1;
  undefined3 extraout_var;
  undefined4 uVar2;
  undefined3 extraout_var_00;
  undefined3 extraout_var_01;
  HWND pHVar3;
  void *extraout_ECX;
  void *extraout_ECX_00;
  void *this;
  undefined2 extraout_var_02;
  
  if (param_2 < 0x21) {
    if (param_2 == 0x20) {
      if ((DAT_004b750c == 0) && (bVar1 = FUN_0047774e(param_1), CONCAT31(extraout_var,bVar1) != 0))
      {
        uVar2 = FUN_00477442(param_1,CONCAT22(extraout_var_02,param_4._0_2_));
        return uVar2;
      }
    }
    else if (param_2 == 2) {
      DAT_004b750c = 0;
    }
  }
  else {
    switch(param_2) {
    case 0x110:
      pHVar3 = GetDlgItem(param_1,0x582);
      FUN_0046280a(&DAT_004b6cd8,pHVar3);
      uVar2 = FUN_0045f670((undefined4 *)&DAT_00492e14);
      FUN_0046337d(&DAT_004b6cd8,uVar2);
      pHVar3 = GetDlgItem(param_1,0x583);
      FUN_0046280a(&DAT_004b6a78,pHVar3);
      uVar2 = FUN_0045f670((undefined4 *)&DAT_00492e14);
      FUN_0046337d(&DAT_004b6a78,uVar2);
      pHVar3 = GetDlgItem(param_1,0x584);
      FUN_0046280a(&DAT_004b74f0,pHVar3);
      uVar2 = FUN_0045f670((undefined4 *)&DAT_00492e14);
      FUN_0046337d(&DAT_004b74f0,uVar2);
      FUN_00476eab(&DAT_004a1b68 + *(int *)(&DAT_004b6cf0 + DAT_004b7504 * 4) * 0x48,param_1);
      break;
    case 0x136:
      FUN_0047128b(param_3,param_4,1,(LONG *)0x0);
      break;
    case 0x138:
      FUN_004775c6(param_1,param_3,param_4,DAT_0048eba4);
      break;
    case 0x200:
      pHVar3 = GetCapture();
      if (((pHVar3 == param_1) && (DAT_004b750c == 0)) &&
         (bVar1 = FUN_0047774e(param_1), CONCAT31(extraout_var_00,bVar1) != 0)) {
        FUN_0047748b(param_1,&DAT_0048eba4);
      }
      break;
    case 0x202:
    case 0x205:
      if ((DAT_004b750c == 0) &&
         (bVar1 = FUN_0047774e(param_1), CONCAT31(extraout_var_01,bVar1) != 0)) {
        DAT_004b750c = DAT_004b750c + 1;
        pHVar3 = GetCapture();
        this = extraout_ECX;
        if (pHVar3 == param_1) {
          ReleaseCapture();
          this = extraout_ECX_00;
        }
        FUN_0047753d(this,param_1,DAT_0048eba4);
        FUN_0047748b(param_1,&DAT_0048eba4);
        DAT_004b750c = DAT_004b750c + -1;
      }
    }
  }
  return 0;
}

