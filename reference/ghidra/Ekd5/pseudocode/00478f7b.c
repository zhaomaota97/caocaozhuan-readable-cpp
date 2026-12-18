/* Ghidra pseudocode, not original source. Address: 00478f7b */

void __thiscall FUN_00478f7b(void *this,HWND param_1)

{
  HWND pHVar1;
  DLGPROC lpDialogFunc;
  LPARAM dwInitParam;
  undefined *local_4c [4];
  undefined *local_3c;
  WPARAM local_38;
  undefined4 local_34 [3];
  uint *local_28;
  HINSTANCE local_18;
  uint local_14 [4];
  
  local_4c[0] = &DAT_0048ec4c;
  local_4c[1] = &DAT_0048ec54;
  local_4c[2] = &DAT_0048ec5c;
  local_4c[3] = &DAT_0048ec64;
  local_3c = &DAT_0048ec70;
  if ((DAT_004b6bbc & 1) == 0) {
    DAT_004b6bbc = DAT_004b6bbc | 1;
    FUN_0040e290((undefined4 *)&DAT_004b6cc8);
    FUN_00481100(0x479155);
  }
  pHVar1 = GetDlgItem(param_1,0x405);
  FUN_0046280a(&DAT_004b6cc8,pHVar1);
  local_18 = (HINSTANCE)GetWindowLongA(param_1,-6);
  local_34[0] = 1;
  local_28 = local_14;
  for (local_38 = 0; (int)local_38 < 5; local_38 = local_38 + 1) {
    FUN_00481190(local_14,(uint *)local_4c[local_38]);
    SendDlgItemMessageA(param_1,0x405,0x1307,local_38,(LPARAM)local_34);
    dwInitParam = 0;
    lpDialogFunc = (DLGPROC)(&PTR_FUN_00487640)[local_38];
    pHVar1 = GetDlgItem(param_1,0x405);
    pHVar1 = CreateDialogParamA(local_18,(LPCSTR)(uint)*(ushort *)(&DAT_00487628 + local_38 * 4),
                                pHVar1,lpDialogFunc,dwInitParam);
    (&DAT_004b6ba8)[local_38] = pHVar1;
  }
  FUN_004790da(DAT_0048e9a8);
  SendDlgItemMessageA(DAT_004b6a90,0x405,0x130c,DAT_0048e9a8,0);
  FUN_00478688(this,param_1);
  return;
}

