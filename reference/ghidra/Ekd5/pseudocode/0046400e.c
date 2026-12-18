/* Ghidra pseudocode, not original source. Address: 0046400e */

LRESULT __fastcall FUN_0046400e(int param_1)

{
  int iVar1;
  LRESULT LVar2;
  
  iVar1 = FUN_0041c3c0(param_1);
  if (iVar1 == 0) {
    LVar2 = 0;
  }
  else {
    LVar2 = SendMessageA(*(HWND *)(param_1 + 0x10),0x1027,0,0);
  }
  return LVar2;
}

