/* Ghidra pseudocode, not original source. Address: 00477697 */

void __cdecl FUN_00477697(HDC param_1,HWND param_2,void *param_3)

{
  tagRECT local_4c;
  undefined1 local_3c [32];
  uint local_1c [6];
  
  local_1c[2] = 0x58e;
  local_1c[3] = 0x58f;
  local_1c[0] = FUN_00409680(param_3,0);
  local_1c[0] = local_1c[0] & 0xff;
  local_1c[1] = FUN_00409680(param_3,1);
  local_1c[1] = local_1c[1] & 0xff;
  local_1c[5] = GetDlgCtrlID(param_2);
  local_1c[4] = 0;
  while( true ) {
    if (1 < (int)local_1c[4]) {
      return;
    }
    if (local_1c[local_1c[4] + 2] == local_1c[5]) break;
    local_1c[4] = local_1c[4] + 1;
  }
  FUN_004613f3(local_3c,0,0,0,0x26);
  GetClientRect(param_2,&local_4c);
  FUN_00461448(local_3c,local_1c[local_1c[4]],100,100);
  FUN_0046146f(local_3c,param_1,&local_4c,(char *)0x0,5);
  return;
}

