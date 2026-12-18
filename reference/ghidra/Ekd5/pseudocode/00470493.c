/* Ghidra pseudocode, not original source. Address: 00470493 */

void __fastcall FUN_00470493(int param_1)

{
  undefined1 uVar1;
  byte bVar2;
  HWND pHVar3;
  undefined3 extraout_var;
  undefined4 uVar4;
  BOOL bEnable;
  undefined4 uVar6;
  CHAR local_24 [32];
  uint uVar5;
  
  pHVar3 = GetDlgItem(*(HWND *)(param_1 + 4),0x415);
  FUN_0046280a((void *)(param_1 + 0x20),pHVar3);
  uVar1 = FUN_00470664(param_1);
  if (CONCAT31(extraout_var,uVar1) == 0) {
    wsprintfA(local_24,s_No__2d___s_0048e7a8,*(undefined4 *)(param_1 + 0xc),&DAT_00486ee8);
    SetDlgItemTextA(*(HWND *)(param_1 + 4),0x3f8,local_24);
    bEnable = 0;
    pHVar3 = GetDlgItem(*(HWND *)(param_1 + 4),0x3f8);
    EnableWindow(pHVar3,bEnable);
    uVar6 = 0x68;
    uVar4 = FUN_0045f670((undefined4 *)&DAT_00492e14);
    MoveToXY((void *)(param_1 + 0x20),uVar4,uVar6);
  }
  else {
    uVar4 = FUN_0045f710(&DAT_004a1140 + *(int *)(param_1 + 0x10) * 0x19);
    wsprintfA(local_24,s_No__2d___s_0048e79c,*(undefined4 *)(param_1 + 0xc),uVar4);
    SetDlgItemTextA(*(HWND *)(param_1 + 4),0x3f8,local_24);
    FUN_00461ef3(local_24,*(int *)(param_1 + 0x10));
    SetDlgItemTextA(*(HWND *)(param_1 + 4),0x5af,local_24);
    bVar2 = FUN_00472c70((int)(&DAT_004a1140 + *(int *)(param_1 + 0x10) * 0x19));
    uVar5 = (uint)bVar2;
    uVar4 = FUN_0045f670((undefined4 *)&DAT_00492e14);
    MoveToXY((void *)(param_1 + 0x20),uVar4,uVar5);
  }
  return;
}

