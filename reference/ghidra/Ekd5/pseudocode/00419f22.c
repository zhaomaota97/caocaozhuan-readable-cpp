/* Ghidra pseudocode, not original source. Address: 00419f22 */

void __cdecl
FUN_00419f22(undefined4 *param_1,undefined4 param_2,undefined4 param_3,int param_4,int param_5,
            undefined4 param_6)

{
  switch(param_6) {
  case 0:
    MoveWindow((HWND)*param_1,param_4 + -0x32,param_5 + -0x32,0x32,0x32,1);
    break;
  case 1:
    MoveWindow((HWND)param_1[1],param_4 + -100,param_5 + -0x32,0x32,0x32,1);
    break;
  case 2:
    MoveWindow((HWND)param_1[2],param_4 + -0x96,param_5 + -0x32,0x32,0x32,1);
    break;
  case 3:
    MoveWindow((HWND)param_1[3],param_4 + -200,param_5 + -0x32,0x32,0x32,1);
  }
  return;
}

