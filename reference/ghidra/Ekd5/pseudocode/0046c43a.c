/* Ghidra pseudocode, not original source. Address: 0046c43a */

void __fastcall FUN_0046c43a(undefined4 *param_1)

{
  HWND pHVar1;
  
  FUN_00472880(param_1 + 2,*param_1);
  pHVar1 = GetDlgItem((HWND)*param_1,0x5b1);
  FUN_004728a0(param_1 + 2,pHVar1);
  (**(code **)(param_1[2] + 0x28))();
  FUN_0044f960(param_1 + 0x1a8,*param_1);
  FUN_00469c60(param_1 + 0x1a8);
  FUN_004623a6((HWND)*param_1,(HWND)param_1[1]);
  return;
}

