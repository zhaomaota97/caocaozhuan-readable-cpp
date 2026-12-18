/* Ghidra pseudocode, not original source. Address: 0046fa85 */

void __fastcall FUN_0046fa85(int param_1)

{
  byte bVar1;
  HWND pHVar2;
  undefined4 uVar4;
  LPCSTR pCVar5;
  BOOL bSigned;
  CHAR *lpString;
  CHAR local_d0 [204];
  uint uVar3;
  
  pCVar5 = &DAT_004b692c;
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),0x523);
  SetWindowTextA(pHVar2,pCVar5);
  pCVar5 = (LPCSTR)FUN_0045f710(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46);
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),0x522);
  SetWindowTextA(pHVar2,pCVar5);
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),0x526);
  FUN_0046280a((void *)(param_1 + 0x2028),pHVar2);
  bVar1 = FUN_0041c330((int)(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46));
  uVar3 = (uint)bVar1;
  uVar4 = FUN_0045f670((undefined4 *)&DAT_00492e10);
  MoveToXY((void *)(param_1 + 0x2028),uVar4,uVar3);
  bVar1 = FUN_0043e320((int)(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46));
  SetDlgItemTextA(*(HWND *)(param_1 + 4),0x3ff,(&PTR_DAT_0048bd40)[bVar1]);
  bSigned = 0;
  bVar1 = FUN_00425ad0((int)(&DAT_004af4c0 + (uint)*(byte *)(param_1 + 0x2024) * 0x46));
  SetDlgItemInt(*(HWND *)(param_1 + 4),0x3f2,(uint)bVar1,bSigned);
  FUN_0040bf82(local_d0,(uint)*(byte *)(param_1 + 0x2024));
  lpString = local_d0;
  pHVar2 = GetDlgItem(*(HWND *)(param_1 + 4),0x525);
  SetWindowTextA(pHVar2,lpString);
  FUN_0046fc40(param_1);
  FUN_0046fd6f(param_1);
  FUN_0046fe96(param_1);
  FUN_0047cae3(0);
  return;
}

