/* Ghidra pseudocode, not original source. Address: 0041b8af */

bool __cdecl FUN_0041b8af(HWND param_1)

{
  LRESULT LVar1;
  
  LVar1 = SendMessageA(param_1,0xf0,0,0);
  return (bool)('\x01' - (LVar1 != 1));
}

