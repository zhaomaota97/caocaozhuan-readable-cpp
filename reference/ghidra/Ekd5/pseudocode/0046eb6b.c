/* Ghidra pseudocode, not original source. Address: 0046eb6b */

void __fastcall FUN_0046eb6b(int param_1)

{
  HWND pHVar1;
  undefined4 uVar2;
  
  uVar2 = 0x521;
  pHVar1 = GetDlgItem(*(HWND *)(param_1 + 4),0x521);
  (**(code **)(*(int *)(param_1 + 0x24) + 0x24))(*(undefined4 *)(param_1 + 4),0x110,pHVar1,uVar2);
  return;
}

