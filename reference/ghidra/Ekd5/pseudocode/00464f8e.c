/* Ghidra pseudocode, not original source. Address: 00464f8e */

void __fastcall FUN_00464f8e(int *param_1)

{
  int iVar1;
  undefined1 local_30 [12];
  undefined4 local_24;
  undefined4 local_20;
  WPARAM local_8;
  
  iVar1 = FUN_00463ecd((int)param_1);
  if ((iVar1 != 0) && (local_8 = FUN_00464535((int)param_1), -1 < (int)local_8)) {
    local_20 = 3;
    local_24 = 0;
    SendMessageA((HWND)param_1[4],0x102b,local_8,(LPARAM)local_30);
    (**(code **)(*param_1 + 0x30))(0xffffffff);
  }
  return;
}

