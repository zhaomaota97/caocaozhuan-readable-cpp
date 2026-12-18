/* Ghidra pseudocode, not original source. Address: 00464535 */

WPARAM __fastcall FUN_00464535(int param_1)

{
  int iVar1;
  LRESULT LVar2;
  WPARAM WVar3;
  WPARAM local_8;
  
  local_8 = 0;
  while ((iVar1 = FUN_0041c3c0(param_1), (int)local_8 < iVar1 &&
         (LVar2 = SendMessageA(*(HWND *)(param_1 + 0x10),0x102c,local_8,2), LVar2 != 2))) {
    local_8 = local_8 + 1;
  }
  WVar3 = FUN_0041c3c0(param_1);
  if (local_8 == WVar3) {
    local_8 = 0xffffffff;
  }
  return local_8;
}

