/* Ghidra pseudocode, not original source. Address: 0046ec96 */

void __fastcall FUN_0046ec96(void *param_1)

{
  HWND pHVar1;
  undefined4 uVar2;
  WPARAM local_38;
  undefined4 local_30 [3];
  CHAR *local_24;
  CHAR local_14 [16];
  
  FUN_004623a6(*(HWND *)((int)param_1 + 4),DAT_004b6a68);
  uVar2 = 0x402;
  pHVar1 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x402);
  (**(code **)(*(int *)((int)param_1 + 0x18) + 0x24))
            (*(undefined4 *)((int)param_1 + 4),0x110,pHVar1,uVar2);
  uVar2 = 0x403;
  pHVar1 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x403);
  (**(code **)(*(int *)((int)param_1 + 0x68) + 0x24))
            (*(undefined4 *)((int)param_1 + 4),0x110,pHVar1,uVar2);
  pHVar1 = GetDlgItem(*(HWND *)((int)param_1 + 4),0x405);
  FUN_0046280a((void *)((int)param_1 + 0xc),pHVar1);
  local_30[0] = 1;
  local_24 = local_14;
  for (local_38 = 0; (int)local_38 < 2; local_38 = local_38 + 1) {
    wsprintfA(local_14,&DAT_0048e784,(&PTR_DAT_00486cc8)[local_38]);
    SendMessageA(pHVar1,0x1307,local_38,(LPARAM)local_30);
  }
  SendMessageA(pHVar1,0x130c,0,0);
  FUN_0046edba(param_1,'\0');
  return;
}

