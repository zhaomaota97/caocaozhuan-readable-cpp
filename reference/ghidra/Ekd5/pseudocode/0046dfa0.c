/* Ghidra pseudocode, not original source. Address: 0046dfa0 */

void __fastcall FUN_0046dfa0(int *param_1)

{
  byte bVar1;
  HWND pHVar2;
  LPCSTR pCVar3;
  BOOL BVar4;
  uint local_c;
  
  SendDlgItemMessageA((HWND)param_1[1],0x59e,0x465,0,(uint)*(byte *)((int)param_1 + 0x41));
  if (*(byte *)((int)param_1 + 0x41) < 2) {
    local_c = (uint)*(byte *)((int)param_1 + 0x41);
  }
  else {
    local_c = 1;
  }
  SendDlgItemMessageA((HWND)param_1[1],0x59e,0x467,0,local_c);
  pHVar2 = GetDlgItem((HWND)param_1[1],0x59d);
  SetFocus(pHVar2);
  SendDlgItemMessageA((HWND)param_1[1],0x59d,0xb1,2,2);
  FUN_0046e1ac(param_1,1,1);
  if (param_1[0xf] == 0) {
    pCVar3 = &DAT_00486ea0;
    pHVar2 = GetDlgItem((HWND)param_1[1],0x59c);
    FUN_00461ddc(pHVar2,pCVar3);
    SetDlgItemTextA((HWND)param_1[1],1,&DAT_00486e80);
  }
  else {
    pCVar3 = &DAT_00486e88;
    pHVar2 = GetDlgItem((HWND)param_1[1],0x59c);
    FUN_00461ddc(pHVar2,pCVar3);
    SetDlgItemTextA((HWND)param_1[1],1,&DAT_00486e78);
    bVar1 = FUN_0040db3e(&DAT_004b0770,*(byte *)(param_1 + 0x11));
    if (0x62 < bVar1) {
      FUN_0045f710(&DAT_004a1140 + param_1[0x11] * 0x19);
      FUN_0046dcbb(param_1,&DAT_00486e18);
      BVar4 = 0;
      pHVar2 = GetDlgItem((HWND)param_1[1],0x59d);
      EnableWindow(pHVar2,BVar4);
      BVar4 = 0;
      pHVar2 = GetDlgItem((HWND)param_1[1],0x59c);
      EnableWindow(pHVar2,BVar4);
      *(undefined1 *)(param_1 + 0x10) = 0;
      FUN_0046dbfc(param_1);
    }
  }
  return;
}

