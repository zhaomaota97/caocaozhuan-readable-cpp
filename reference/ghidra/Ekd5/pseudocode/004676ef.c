/* Ghidra pseudocode, not original source. Address: 004676ef */

void __fastcall FUN_004676ef(int *param_1)

{
  LPARAM lParam;
  
  lParam = FUN_0045f670((undefined4 *)&DAT_00492e18);
  SendMessageA((HWND)param_1[4],0x1003,1,lParam);
  FUN_00466548(param_1);
  return;
}

