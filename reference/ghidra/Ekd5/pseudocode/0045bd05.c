/* Ghidra pseudocode, not original source. Address: 0045bd05 */

void FUN_0045bd05(HDC param_1,HWND param_2)

{
  int iVar1;
  undefined4 uVar2;
  undefined4 local_10;
  undefined4 local_c [2];
  
  iVar1 = GetDlgCtrlID(param_2);
  if (iVar1 < 0x508) {
    if (iVar1 == 0x507) {
      local_10 = 0;
    }
    else if (iVar1 == 2) {
      FUN_00471981(param_1,param_2,1,(undefined4 *)0x0,(LONG *)0x0);
      return;
    }
  }
  else if (iVar1 == 0x508) {
    local_10 = 1;
  }
  else if (iVar1 == 0x509) {
    local_10 = 2;
  }
  else if (iVar1 == 0x50b) {
    local_10 = 3;
  }
  uVar2 = FUN_0045f670((undefined4 *)&DAT_00492e1c);
  FUN_0040b73e(local_c,uVar2,local_10);
  FUN_00471981(param_1,param_2,1,local_c,(LONG *)0x0);
  return;
}

