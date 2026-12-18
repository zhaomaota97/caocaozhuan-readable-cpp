/* Ghidra pseudocode, not original source. Address: 0046063d */

void FUN_0046063d(HWND param_1,uint param_2,HWND param_3,LPARAM param_4)

{
  if (param_2 == 0x111) {
    DefWindowProcA(param_1,0x111,(WPARAM)param_3,param_4);
  }
  else {
    FUN_0047ef5f(param_1,param_2,param_3,param_4);
  }
  return;
}

